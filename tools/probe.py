"""Check a standalone timing ROM without opening a battery on disk."""
from io import BytesIO
from pathlib import Path
from pyboy import PyBoy

symbol = {row[1]: int(row[2], 16)
          for row in map(str.split, Path('build/probe.noi').read_text().splitlines())
          if len(row) == 3 and row[0] == 'DEF'}
p = PyBoy(BytesIO(Path('build/probe.gbc').read_bytes()), window='null', sound_emulated=False)
p.set_emulation_speed(0)

def value(name):
    a = symbol['_' + name]
    return p.memory[a] + (256 * p.memory[a+1] if name == 'ticks' else 0)

try:
    p.tick(120, False)
    base = value('ticks')
    p.tick(600, False)
    elapsed = value('ticks') - base
    print(elapsed, value('peak'), value('lastline'), hex(p.memory[0xff4d]))
    assert elapsed == 600 and p.memory[0xff4d] & 0x80
finally:
    p.stop(save=False)
