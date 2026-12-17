"""Run the release ROM from title to ending with PyBoy button inputs.

All reads use the matching linker's symbols. No live memory writes or emulated
checkpoints. Battery corruption tests use separate cold boots and BytesIO.
"""
import argparse
import hashlib
from binascii import crc_hqx
from io import BytesIO
from pathlib import Path

import numpy as np
from pyboy import PyBoy

ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'dist' / 'wickwing.gbc'
TITLE, HOME, PLAY, LOOT, PAUSE, OPTIONS, DEAD, STORY, END, BOOK, GUIDE, QUIT, VAULT = range(13)
RELIQUARY, HUNT, BAZAAR, SPRING, GUARDIAN, CRYPT = range(6)
# SDCC uses packed, little-endian fields. Offsets into Fight in fight.h.
ENEMY, STRIDE, BULLET, WALL, DIFFICULTY = 19, 21, 82, 132, 141
LOCK = DIFFICULTY + 2


def distance(x, y, target):
    return max(abs(target[0] - x), abs(target[1] - y))


def toward(x, y, gx, gy):
    keys = set()
    if x != gx:
        keys.add('left' if gx < x else 'right')
    if y != gy:
        keys.add('up' if gy < y else 'down')
    return keys


class Pilot:
    def __init__(self, rom=ROM, battery=None, verbose=False, capture=None):
        self.addr = {}
        for line in rom.with_suffix('.noi').read_text().splitlines():
            fields = line.split()
            if len(fields) == 3 and fields[0] == 'DEF' and fields[1].startswith('_'):
                self.addr[fields[1][1:]] = int(fields[2], 16)
        self.gb = PyBoy(BytesIO(rom.read_bytes()), window='null', sound_emulated=True,
                        ram_file=BytesIO(battery) if battery is not None else None)
        self.gb.set_emulation_speed(0)
        self.mem = self.gb.memory
        self.buttons = set()
        self.frames = self.fight_frames = self.missed = self.overfull = 0
        self.max_line = self.max_objects = self.max_shots = 0
        self.verbose = verbose
        self.capture = capture
        self.shots = set()
        self.oam_age = [0, 0, 0, 0]
        self.bosses = set()
        self.phases = set()
        self.visited = set()
        self.sounds = set()
        self.seek_secret = False
        self.prefer_first = False
        self.vaults = set()
        self.routes = set()
        self.playing = set()
        self.activation = 0
        self.tick((), 180)
        assert self.state == TITLE and self.word('tick')
        assert self.mem[0xff4d] & 0x80, 'double-speed not enabled'
        self.snap('title')

    def close(self):
        out = BytesIO()
        self.gb.stop(ram_file=out)
        return out.getvalue()

    def read(self, key, offset=0):
        return self.mem[self.addr[key] + offset]

    def word(self, key, offset=0):
        return self.read(key, offset) | self.read(key, offset + 1) << 8

    def data(self, key, length):
        addr = self.addr[key]
        return self.mem[addr:addr+length]

    @property
    def state(self):
        return self.read('state')

    @property
    def depth(self):
        return self.read('run', 9)

    def tick(self, buttons=(), n=1):
        buttons = set(buttons)
        for key in self.buttons - buttons:
            self.gb.button_release(key)
        for key in buttons - self.buttons:
            self.gb.button_press(key)
        self.buttons = buttons
        self.gb.tick(n, True, True)
        self.frames += n

    def press(self, key):
        self.tick((), 3)
        self.tick([key], 3)
        self.tick((), 6)

    def snap(self, name):
        if self.capture and name not in self.shots:
            self.capture.mkdir(exist_ok=True, parents=True)
            self.gb.screen.image.save(self.capture / (name + '.png'))
            self.shots.add(name)

    def signal(self, frames=48):
        samples = []
        for _ in range(frames):
            self.tick()
            samples.append(self.gb.sound.ndarray.copy())
        return np.min(np.concatenate(samples).std(axis=0))

    def start(self, weapon=0, hard=False):
        self.press('a')
        if self.state == HOME:
            self.snap('home')
            for _ in range(weapon):
                self.press('right')
            if hard:
                self.press('up')
            self.snap(f'weapon-{weapon}-ready')
            self.press('a')
        assert self.state == PLAY, ('start failed', self.state)

    def sample_oam(self):
        # Y overlap counts even off the left/right edges. In 8x16 mode
        # any ten survivors must fit in a 16-pixel inclusive Y interval.
        ys = sorted(y for y in self.mem[0xfe00:0xfea0:4] if 0 < y < 160)
        self.max_objects = max(self.max_objects, len(ys))
        begin = count = 0
        for i, y in enumerate(ys):
            while y - ys[begin] >= 16:
                begin += 1
            count = max(count, i - begin + 1)
        self.max_line = max(self.max_line, count)
        self.overfull += count > 10
        if self.capture:
            oam = self.mem[0xfe00:0xfea0]
            visible = {oam[i+2] for i in range(0, 160, 4)
                       if 0 < oam[i] < 160 and not oam[i+3] & 8}
            # Current OAM is queued for the next scan. Capture the second
            # displayed tick, or wait for the needle to clear the flame.
            sprites = ({64, 66, 68, 70}, {74, 112}, {104, 106, 108, 110}, {78})
            for i, tiles in enumerate(sprites):
                self.oam_age[i] = self.oam_age[i] + 1 if visible & tiles else 0
                if self.oam_age[i] == (3, 6, 3, 3)[i]:
                    self.snap(f'attack-{i}' if i < 3 else f'heat-{self.read("region")}')

    def walk(self, f, gx, gy):
        x, y = f[:2]
        # Go around columns. Align with the nearer free edge before crossing.
        for i in range(WALL, WALL+9, 3):
            a, b, kind = f[i:i+3]
            if kind != 1:
                continue
            if abs(y-b) < 14 and abs(x-a) == 14 and (gx-a)*(x-a) <= 0:
                return toward(x, y, x, b + (14 if gy >= b else -14))
            if abs(x-a) <= 14 and abs(y-b) == 14 and (gy-b)*(y-b) <= 0:
                if abs(x-a) == 14:
                    return toward(x, y, x, gy)
                return toward(x, y, a + (14 if gx >= a else -14), y)
        return toward(x, y, gx, gy)

    def attack(self, f):
        x, y, hp, maximum, weapon = f[:5]
        enemies = [f[i:i+STRIDE] for i in range(ENEMY, BULLET, STRIDE) if f[i+2]]
        shots = [f[i:i+5] for i in range(BULLET, BULLET+40, 10) if f[i+2]]
        self.max_shots = max(self.max_shots, len(shots))
        if not enemies:
            return set()
        foe = min(enemies, key=lambda e: distance(x, y, e))
        gx, gy, kind = foe[:3]
        d = distance(x, y, foe)
        boss = kind >= 7
        if boss:
            self.bosses.add(kind)
            if foe[9]:
                self.phases.add(kind)
                if not foe[8] and not f[14] and d > 22 and (shots or kind == 8):
                    self.snap(f'phase-{kind}')
            if foe[7] == 1 and not foe[8] and d > 26:
                self.snap(f'boss-{kind}')
        if len(enemies) == 3:
            self.snap(f'pack-{self.read("region")}')
        if f[16]:
            self.sounds.add(f[16])
        keys = self.walk(f, gx, gy)
        threat = any(distance(x, y, s) <= 14 for s in shots)
        for e in enemies:
            if distance(x, y, e) > 42:
                continue
            if e[2] in (3, 8):
                threat |= e[10] == 2 and e[11] <= 7
            elif e[10] == 2 or (e[10] == 1 and e[11] <= 3):
                threat = True
        # Pass through a foe to charge up. Save a dodge for aimed lunges.
        if not f[8] and not f[7] and 'b' not in self.buttons:
            safe = foe[10] == 3 or (foe[10] == 0 and foe[11] >= 13)
            if (threat and f[9] < 4) or (safe and not f[10] and d <= 30):
                keys.add('b')
                return keys
        reach = (26, 48, 18)[weapon] + 7 * boss
        if d <= reach:
            keys.add('a')
        return keys

    def leave(self, f):
        # Prefer treasure, shrines when injured, then normal encounters.
        rating = [4, 1, 2, 5 if f[2] + 2 < f[3] else 0, 4, 5]
        x, y = f[:2]
        goal = 40 if rating[self.read('left')] >= rating[self.read('right')] else 120
        if self.seek_secret and self.read('crack'):
            goal = 80
        # Align above the last obstacle before moving north to avoid
        # entering a side door while approaching the hidden seam.
        if y <= 52 and x != goal and not f[7]:
            return toward(x, y, goal, y)
        keys = self.walk(f, goal, 38)
        if abs(x - goal) <= 5 and y <= 46:
            keys.add('up')
            if goal == 80 and not f[8]:
                keys.add('b')
        return keys

    def room_frame(self):
        f = self.data('f', LOCK + 1)
        # The LCD can finish drawing while the lethal hit is being
        # committed. Verify the transition before sampling another tick.
        if not f[2] and self.read('age') >= 5:
            self.tick((), 2)
            assert self.state == DEAD
            return
        active = not self.read('cleared') and self.read('age') >= 5 and f[15]
        if active:
            assert 14 <= f[0] <= 146 and 38 <= f[1] <= 130, 'escaped room'
            assert 0 < f[2] <= f[3], 'invalid health'
            assert (f[DIFFICULTY] >> 4) & 3 == self.read('run', 19), 'oath lost in combat'
            for i in range(WALL, WALL+9, 3):
                if f[i+2] == 1:
                    assert distance(f[0], f[1], f[i:i+2]) > 13, 'inside column'
            channels = self.mem[0xff26] & 15
            self.activation |= channels
            if channels & 2 and self.read('profile', 4):
                self.playing.add('boss' if self.read('boss') else self.read('region'))
        if self.depth not in self.visited and self.read('age') >= 5:
            self.visited.add(self.depth)
            self.routes.add(self.read('run', 15))
            self.snap(f'room-{self.depth:02d}')
            if self.verbose:
                print('room', self.depth, 'HP', f[2:4], 'foes', f[ENEMY+2:BULLET:STRIDE],
                      'seals', hex(self.word('run', 2)), 'elapsed', self.frames, flush=True)
        before = self.word('tick')
        self.tick(self.leave(f) if self.read('cleared') else self.attack(f))
        if active and self.state == PLAY and not self.read('cleared') and self.read('f', 15):
            self.fight_frames += 1
            self.missed += (self.word('tick') - before) % 65536 != 1
            self.sample_oam()

    def loot(self):
        if self.prefer_first:
            self.tick((), 3)
            if self.read('cost') > self.read('run', 13):
                self.press('up')
            self.press('a')
            return
        self.tick((), 6)
        self.snap('loot')
        offers = self.data('offers', 3)
        # Favor one block in every room, siphon, then ignition damage.
        priority = [5, 8, 14, 4, 6, 0, 2, 12, 10, 11, 7, 1, 3, 13, 15, 9, 16]
        if self.read('run', 10) < 5:
            priority.insert(2, 16)
        choice = min(range(3), key=lambda i: priority.index(offers[i]))
        if self.read('cost') > self.read('run', 13):
            choice = 2
        if self.read('cost'):
            self.snap('shop')
        for _ in range(choice):
            self.press('down')
        self.press('a')

    def play(self, stop=None):
        for _ in range(24000):
            state = self.state
            if state == stop:
                return state
            if state == PLAY:
                self.room_frame()
            elif state == LOOT:
                self.loot()
            elif state == STORY or state == VAULT:
                self.tick((), 6)
                oath = state == STORY and self.depth == 4
                if oath:
                    # Hook takes Flame, Needle takes Ghost, Talons take Blood.
                    choice = self.read('run', 12)
                    for _ in range(choice):
                        self.press('down')
                    assert self.read('cursor') == choice
                    self.snap(f'oath-{choice+1}')
                if state == VAULT:
                    self.vaults.add(self.depth)
                    self.snap('vault')
                else:
                    self.snap(f'story-{self.depth}')
                self.press('a')
                if oath:
                    assert self.read('run', 19) == choice + 1, 'oath missing on next floor'
            elif state in (END, DEAD):
                self.tick((), 20)
                self.snap('ending' if state == END else 'death')
                return state
            else:
                raise AssertionError(('unexpected screen', state))
        raise AssertionError(('stalled', self.state, self.depth, self.data('f', LOCK + 1)))

    def report(self):
        print(f'seed {self.word("run")} weapon {self.read("run", 12)} hard {self.read("run", 14)} '
              f'oath {self.read("run", 19)} rooms {len(self.visited)} phases {sorted(self.phases)} vaults {sorted(self.vaults)} '
              f'combat {self.fight_frames} frames, missed {self.missed}, peak LY {self.read("peak")}, '
              f'objects {self.max_objects}, scanline {self.max_line}, overflow frames {self.overfull}, '
              f'enemy shots {self.max_shots}, HP {self.read("f", 2)}, state {self.state}', flush=True)


def smoke(rom, verbose, capture):
    bot = Pilot(rom, verbose=verbose, capture=capture)
    try:
        assert bot.signal(60) > 0.5
        bot.start()
        assert bot.read('f') == 80
        bot.tick(['left'], 11)
        assert bot.read('f') < 80
        bot.press('start')
        assert bot.state == PAUSE
        bot.snap('pause')
        before = bot.data('f', LOCK+1)
        bot.tick(['a', 'right'], 25)
        assert before == bot.data('f', LOCK+1), 'pause leaked'
        bot.press('start')
        assert bot.state == PLAY
        assert bot.play(stop=LOOT) == LOOT
        bot.tick((), 10)
        bot.snap('reward')
        assert 3 in bot.sounds and 8 in bot.sounds, 'missing ignite or critical'
        bot.report()
        first = bot.data('offers', 3)
        bot.press('b')
        assert not bot.read('run', 18) and bot.data('offers', 3) != first
        assert bot.read('run', 13) == 2
        rerolled = bot.data('offers', 3)
        bot.press('b')
        assert bot.data('offers', 3) == rerolled and bot.read('run', 13) == 2
        bot.loot()
        assert bot.depth == 1 and bot.state == PLAY
        print('PASS title stereo, movement, pause, first fight, exit and loot', sorted(bot.sounds))
    finally:
        battery = bot.close()
    return battery


def records(rom, battery):
    assert len(battery) == 8192
    slots = [bytearray(battery[i:i+40]) for i in (0, 256)]
    for record in slots:
        assert record[:4] == b'\xa5WK\x01'
        assert int.from_bytes(record[38:], 'little') == crc_hqx(record[1:38], 0xffff)
    newest = max(range(2), key=lambda i: int.from_bytes(slots[i][4:6], 'little'))
    for name in ('clean', 'bad_crc', 'bad_version', 'bad_weapon', 'bad_oath', 'interrupted', 'wrapped', 'both_bad'):
        data = bytearray(battery)
        start = newest * 256
        if name == 'bad_crc':
            data[start+23] ^= 1
        elif name == 'bad_version':
            data[start+3] = 2
            data[start+38:start+40] = crc_hqx(data[start+1:start+38], 0xffff).to_bytes(2, 'little')
        elif name in ('bad_weapon', 'bad_oath'):
            if name == 'bad_weapon':
                data[start+30] = 3
            else:
                data[start+37] = 4
            data[start+38:start+40] = crc_hqx(data[start+1:start+38], 0xffff).to_bytes(2, 'little')
        elif name == 'wrapped':
            for block, seq in ((start, 0), (256-start, 65535)):
                data[block+4:block+6] = seq.to_bytes(2, 'little')
                data[block+38:block+40] = crc_hqx(data[block+1:block+38], 0xffff).to_bytes(2, 'little')
        elif name == 'interrupted':
            data[start] = 0
        elif name == 'both_bad':
            data[15] ^= 1
            data[256+35] ^= 1
        restored = Pilot(rom, battery=data)
        try:
            if name == 'both_bad':
                assert restored.read('run', 8) == 0
                assert restored.read('profile', 4) == restored.read('profile', 5) == 1
                assert restored.word('profile') == 0
            else:
                record = slots[newest if name in ('clean', 'wrapped') else 1 - newest]
                assert bytes(restored.data('profile', 12)) == record[6:18]
                assert bytes(restored.data('run', 20)) == record[18:38]
                restored.start()
                assert restored.depth == record[27]
        finally:
            restored.close()
    print('PASS cold continue, independent CRC16, corrupted, incompatible, interrupted and blank saves')



def defeat(rom, capture):
    bot = Pilot(rom, capture=capture)
    try:
        bot.start()
        original = bot.word('run')
        for _ in range(150):
            bot.tick((), 16)
            if bot.state == DEAD:
                break
        assert bot.state == DEAD and bot.read('run', 8) == 0
        assert bot.read('profile', 10) == 1
        assert bot.signal() > 0.5
        bot.snap('death')
        bot.press('a')
        assert bot.state == PLAY and bot.depth == 0 and bot.word('run') != original
    finally:
        battery = bot.close()
    retry = Pilot(rom, battery)
    try:
        assert retry.read('profile', 10) == 1 and retry.read('run', 8) == 1
        print('PASS incoming damage, defeat signal, retry and cold death count')
    finally:
        retry.close()


def controls(rom, capture):
    bot = Pilot(rom, capture=capture)
    try:
        bot.press('b')
        assert bot.state == BOOK
        bot.snap('journal')
        bot.press('right')
        assert bot.read('cursor') == 1
        bot.press('a')
        assert bot.state == GUIDE and bot.read('cursor') == 0
        for page in range(5):
            bot.snap(f'guide-{page}')
            bot.press('a')
            assert bot.read('cursor') == ((page + 1) % 5), 'A should turn to next page'
        bot.press('b')
        assert bot.state == TITLE
        bot.press('select')
        assert bot.state == OPTIONS
        bot.snap('options')
        bot.press('a')
        assert not bot.read('profile', 4) and bot.read('profile', 5)
        bot.tick((), 30)
        assert bot.signal(20) == 0, 'music failed to mute'
        bot.tick(['down'], 2)
        assert bot.signal(12) > 0.3, 'muting music also muted effects'
        bot.press('a')
        assert not bot.read('profile', 5)
        bot.press('b')
        assert bot.state == TITLE
        bot.tick((), 25)
        assert bot.signal() == 0
    finally:
        battery = bot.close()
    bot = Pilot(rom, battery, capture=capture)
    try:
        assert not bot.read('profile', 4) and not bot.read('profile', 5)
        assert bot.signal() == 0
        bot.start()
        bot.press('start')
        bot.press('a')
        assert bot.state == GUIDE
        bot.snap('guide')
        bot.press('select')
        assert bot.state == QUIT
        bot.snap('quit')
        bot.press('b')
        assert bot.state == PAUSE
        bot.press('left')
        assert bot.read('cursor') == 15
        bot.press('select')
        assert bot.state == OPTIONS
        bot.press('a')
        assert bot.signal(60) > 0.5, 'music should play without effects'
        bot.press('down')
        bot.press('a')
        bot.press('b')
        assert bot.state == PAUSE
        assert bot.read('profile', 4) and bot.read('profile', 5)
        assert bot.signal() > 0.5
        bot.press('b')
        assert bot.state == PLAY
    finally:
        battery = bot.close()
    bot = Pilot(rom, battery)
    try:
        assert bot.read('profile', 4) and bot.read('profile', 5)
        assert bot.read('run', 8)
        bot.start()
        for key in ('start', 'a', 'select', 'a'):
            bot.press(key)
        assert bot.state == TITLE and not bot.read('run', 8)
        print('PASS journal, all guide pages, quit/cancel, persistent audio controls and silence')
    finally:
        bot.close()


def campaign(rom, verbose, capture, battery, weapon, hard, secret, wait, previous):
    bot = Pilot(rom, battery, verbose, capture)
    try:
        if wait:
            bot.tick((), wait)
        bot.seek_secret = secret
        wins = bot.read('profile', 6)
        if battery:
            assert bot.read('run', 19) == previous, 'previous oath did not persist'
        bot.start(weapon, hard)
        assert bot.read('run', 19) == 0, 'oath carried to a new run'
        assert bot.read('run', 12) == weapon and bot.read('run', 14) == hard
        result = bot.play()
        assert result == END
        assert not bot.read('run', 8)
        assert bot.read('profile', 6) == wins + 1
        assert bot.word('profile', 2) > 0
        assert bot.read('profile', 7) == 7 and bot.read('profile', 11) == 2
        assert bot.read('profile', 9) & (2 if secret else 1)
        assert bot.read('run', 16) == (3 if secret else 0)
        assert bot.read('run', 19) == weapon + 1
        assert bot.visited == set(range(15))
        assert bot.bosses == bot.phases == {7, 8, 9}
        assert bot.playing == {0, 1, 2, 'boss'} and bot.activation == 15
        assert not bot.missed and not bot.overfull
        assert len(bot.vaults) == (3 if secret else 0)
        assert bot.signal() > 0.5
        bot.press('a')
        assert bot.state == TITLE
        bot.press('b')
        assert bot.state == BOOK
        bot.snap('journal-victory')
    finally:
        bot.report()
        out = bot.close()
    return out


def campaigns(rom, verbose, capture):
    battery = None
    runs = ((0, False, True, 0), (1, False, False, 0), (2, True, True, 0))
    previous = 0
    for weapon, hard, secret, wait in runs:
        folder = capture if not weapon or not capture else capture / f'weapon-{weapon}'
        battery = campaign(rom, verbose, folder, battery, weapon, hard, secret, wait, previous)
        previous = weapon + 1
    bot = Pilot(rom, battery)
    try:
        assert bot.read('profile', 6) == len(runs) and not bot.read('run', 8)
        assert bot.read('profile', 8) == 7 and bot.read('profile', 9) == 3
        assert bot.read('run', 19) == 3
        previous_seed = bot.word('run')
        bot.press('a')
        bot.press('select')
        assert bot.state == PLAY and bot.word('run') == previous_seed
        print('PASS three victories, all weapons and oaths, both endings, replay seed and cold unlocks')
    finally:
        bot.close()


def fixture(seed, depth, weapon, route, seals, music=1, sound=1):
    """Synthetic v1 checkpoint for extreme-load tests only, separate from runs."""
    record = bytearray(40)
    record[:6] = b'\xa5WK\x01\x01\x00'
    record[6:8] = seals.to_bytes(2, 'little')
    record[10:18] = bytes([music, sound, 1, 7, 0, 1, 0, 2])
    record[18:20] = record[22:24] = seed.to_bytes(2, 'little')
    record[20:22] = seals.to_bytes(2, 'little')
    record[26:] = bytes([1, depth, 10, 10, weapon, 20, 1, route, 0, 0, 1, 0, 0, 0])
    if depth > 4:
        record[37] = weapon + 1
    record[38:] = crc_hqx(record[1:38], 0xffff).to_bytes(2, 'little')
    return record.ljust(8192, b'\x00')


def merchant(rom, capture):
    # Enter the stall with a funded checkpoint, spend the free redraw,
    # then three coins on the next redraw and four on the purchase.
    bot = Pilot(rom, fixture(9123, 6, 0, BAZAAR, 0x4121), capture=capture)
    try:
        bot.start()
        assert bot.play(stop=LOOT) == LOOT
        bot.tick((), 4)
        bot.snap('shop')
        assert bot.read('cost') == 4
        before = bot.read('run', 13)
        bot.press('b')
        bot.press('b')
        assert bot.read('run', 13) == before - 3
        seal = bot.read('offers')
        bot.press('a')
        assert bot.state == PLAY and bot.depth == 7
        assert bot.read('run', 13) == before - 7
        assert bot.word('run', 2) & (1 << seal)
        print('PASS stall fixture, paid redraw, purchase price and equipped seal')
    finally:
        bot.close()


def stress(rom, verbose, capture):
    # Trigger many combat effects simultaneously, fill the boss projectile
    # pool, and drive the 3-enemy encounters. Supplied saves can exceed the
    # number of seals normally obtainable at that stage.
    checks = frames = missed = overfull = scanline = objects = peak = shots = 0
    kinds = set()
    for i, depth in enumerate((10, 11, 12, 13, 4, 9, 14)):
        for weapon in (0, 1, 2):
            route = GUARDIAN if depth % 5 == 4 else HUNT
            battery = fixture(6541 + i * 311 + weapon * 31, depth, weapon, route, 0xffff)
            bot = Pilot(rom, battery, verbose, capture / 'stress' if capture else None)
            try:
                bot.start()
                assert bot.depth == depth and bot.read('f', 4) == weapon
                assert bot.word('f', 17) == 0xffff
                for _ in range(1500):
                    if bot.state != PLAY or bot.read('cleared'):
                        break
                    bot.room_frame()
                assert bot.fight_frames > 0
                frames += bot.fight_frames
                missed += bot.missed
                overfull += bot.overfull
                scanline = max(scanline, bot.max_line)
                objects = max(objects, bot.max_objects)
                peak = max(peak, bot.read('peak'))
                shots = max(shots, bot.max_shots)
                kinds.update(bot.bosses)
                checks += 1
            finally:
                bot.close()
    print(f'Fixture load, {checks} starts, {frames} measured frames, missed {missed}, '
          f'objects {objects}, max line {scanline}, overflow frames {overfull}, '
          f'peak LY {peak}, enemy shots {shots}')
    assert kinds == {7, 8, 9} and shots == 4
    assert not missed and not overfull


def pairs(rom, n):
    # The same pickup policy and title wait for each pair. This is a
    # controller comparison, not a prediction of human win rates.
    class Chase(Pilot):
        def attack(self, f):
            buttons = super().attack(f)
            buttons.discard('b')
            buttons.add('a')
            return buttons

    for first in (False, True):
        wins = [0, 0]
        for index in range(n):
            seeds = []
            for mode, driver in enumerate((Pilot, Chase)):
                bot = driver(rom)
                try:
                    bot.tick((), 1 + 11 * index)
                    bot.start()
                    bot.prefer_first = first
                    seeds.append(bot.word('run'))
                    wins[mode] += bot.play() == END
                    assert not bot.overfull and not bot.missed
                finally:
                    bot.close()
            assert seeds[0] == seeds[1]
        policy = 'first offer' if first else 'defensive picks'
        print(f'{policy}, {n} matched seeds, dash pilot {wins[0]} wins, chase pilot {wins[1]} wins')


def compare(rom, web_rom):
    """A Web build has separate symbols and a different cartridge header.
    Use only controller inputs, observed frames and the first battery record.
    """
    sequence = [(None, 180), ('a', 18), ('a', 18), ('up', 16), ('start', 14),
                ('start', 14), ('b', 6), ('a', 14)]

    def capture(path):
        gb = PyBoy(BytesIO(path.read_bytes()), window='null')
        gb.set_emulation_speed(0)
        battery = BytesIO()
        frames = []
        try:
            for button, frames_to_wait in sequence:
                if button:
                    gb.button(button, delay=5)
                gb.tick(frames_to_wait, True)
                frames.append(gb.screen.ndarray.tobytes())
        finally:
            gb.stop(ram_file=battery)
        assert len(set(frames)) >= 5
        record = battery.getvalue()[:40]
        assert record[:4] == b'\xa5WK\x01'
        return frames, record

    print(web_rom, hashlib.sha256(web_rom.read_bytes()).hexdigest())
    native, left = capture(rom)
    web, right = capture(web_rom)
    assert native == web, ('screen differences', [i for i in range(len(web)) if native[i] != web[i]])
    # DIV can change the random seed across builds. Those bytes and the
    # checksum need not match. Verify game state and settings separately.
    assert left[6:18] + left[24:38] == right[6:18] + right[24:38]
    for record in (left, right):
        assert int.from_bytes(record[38:], 'little') == crc_hqx(record[1:38], 0xffff)
    print('PASS native and web ROMs match on 8 PyBoy frames and first save state')


def validate_header(rom):
    data = rom.read_bytes()
    assert data[0x134:0x13c] == b'WICKWING'
    assert data[0x143] == 0xc0 and data[0x147] == 0x1b and data[0x149] == 2
    assert len(data) == 32768 << data[0x148]
    assert (sum(data[0x134:0x14e]) + 25) % 256 == 0
    actual = (sum(data[:0x14e]) + sum(data[0x150:])) % 65536
    assert actual == int.from_bytes(data[0x14e:0x150], 'big')
    print('PASS CGB-only MBC5, battery, 8 KiB SRAM and both checksums')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--rom', type=Path, default=ROM)
    parser.add_argument('--capture', type=Path)
    parser.add_argument('--verbose', action='store_true')
    parser.add_argument('--smoke', action='store_true')
    parser.add_argument('--stress', action='store_true')
    parser.add_argument('--compare', type=Path, metavar='WEB_ROM')
    parser.add_argument('--pairs', type=int, default=0, metavar='N',
                        help='test N start delays with 2 control policies and 2 loot policies')
    args = parser.parse_args()
    rom = args.rom
    print(rom.name, hashlib.sha256(rom.read_bytes()).hexdigest())
    validate_header(rom)
    records(rom, smoke(rom, args.verbose, args.capture))
    defeat(rom, args.capture)
    if args.compare:
        compare(rom, args.compare)
    if args.stress:
        stress(rom, args.verbose, args.capture)
    if not args.smoke:
        controls(rom, args.capture)
        merchant(rom, args.capture / 'fixture' if args.capture else None)
        campaigns(rom, args.verbose, args.capture)
    if args.pairs > 0:
        pairs(rom, args.pairs)
