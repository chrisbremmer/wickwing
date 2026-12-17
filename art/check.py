"""Check PyBoy animation and instrumented attack frames after a build."""
from collections import Counter
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from pilot import Pilot, ROM, fixture, PLAY, HUNT, GUARDIAN, BULLET

WEAPONS = ((64, 66, 68, 70), (74, 112), (104, 106, 108, 110))


def ambient(toggle):
    evidence = ROM.parent.parent / 'build' / 'motion'
    p = Pilot(ROM, capture=evidence / 'alternate' if toggle else evidence)
    try:
        if toggle:
            # Journal, cursor movement and back cause three background swaps.
            for key in ('b', 'down', 'b'):
                p.press(key)
        base = 0x9c00 if p.mem[0xff40] & 8 else 0x9800
        eye_frames = Counter()
        for _ in range(256):
            p.tick()
            crop = p.gb.screen.ndarray[24:40, 72:88].tobytes()
            eye_frames[crop] += 1
            p.snap(f'eyes-{len(eye_frames)}')
        assert len(eye_frames) == 2 and min(eye_frames.values()) >= 4, 'missing blink'
        p.start()
        torch_frames = set()
        for _ in range(44):
            p.tick()
            crop = p.gb.screen.ndarray[16:32, 8:16].tobytes()
            torch_frames.add(crop)
            p.snap(f'torch-{len(torch_frames)}')
        assert len(torch_frames) >= 3, 'missing torch poses'
        for _ in range(400):
            if p.read('cleared'):
                break
            p.room_frame()
        assert p.read('cleared'), 'first fight did not clear'
        for i in range(12):
            p.snap(f'doors-{i:02}')
            p.tick()
        assert base == (0x9c00 if p.mem[0xff40] & 8 else 0x9800)
        for x in (4, 14):
            gate = [p.mem[base + y*32 + x + j] for y in (2, 3) for j in (0, 1)]
            assert gate == [9, 10, 11, 12], 'gate graphic missing on displayed map'
        print(f'PASS {base:#06x} blink, torch and open gates')
        return base
    finally:
        p.close()


def measure(context):
    p, counts, weapon = context
    if p.state != PLAY or p.read('cleared'):
        return
    # At the start of sound_tick, the previous simulation and its shadow
    # sprites agree. A PyBoy frame boundary alone can land mid-update.
    f = p.data('f', BULLET + 50)
    needle = BULLET + 40
    if not (f[needle+2] if weapon == 1 else f[11]):
        return
    counts['active', weapon] += 1
    o = p.data('shadow_OAM', 160)
    visible = {o[k+2] for k in range(0, 160, 4) if o[k] and not o[k+3] & 8}
    if visible.intersection(WEAPONS[weapon]):
        return
    counts['hidden', weapon] += 1
    # Conservative bound. Two objects separated by 16 scanlines cannot overlap.
    dy = (f[6] + 128) % 256 - 128
    y = f[needle+1] + 8 if weapon == 1 else f[1] + 13*dy + 8
    occupied = sum(1 for row in o[::4] if row and abs(row-y) < 16)
    if occupied <= (9 if weapon == 1 else 8):
        counts['avoidable', weapon] += 1


def attacks():
    counts = Counter()
    for i, depth in enumerate((10, 11, 12, 13, 4, 9, 14)):
        for weapon in range(3):
            route = GUARDIAN if depth % 5 == 4 else HUNT
            battery = fixture(6541 + i*311 + weapon*31, depth, weapon, route, 0xffff)
            p = Pilot(ROM, battery)
            try:
                p.start()
                assert p.depth == depth and p.read('f', 4) == weapon
                # A transient breakpoint on the in-memory copy, never on disk.
                address = p.addr['sound_tick']
                p.gb.hook_register(address >> 16, address & 65535, measure, (p, counts, weapon))
                for _ in range(1500):
                    if p.state != PLAY or p.read('cleared'):
                        break
                    p.room_frame()
            finally:
                p.close()
    for w, name in enumerate(('Hook', 'Needle', 'Talons')):
        active, hidden, avoidable = (counts[k, w] for k in ('active', 'hidden', 'avoidable'))
        print(f'{name} active {active}, hidden {hidden}, potentially avoidable {avoidable}')
        assert active > 0 and hidden < active and not avoidable


if __name__ == '__main__':
    attacks()
    bases = {ambient(False), ambient(True)}
    assert bases == {0x9800, 0x9c00}
