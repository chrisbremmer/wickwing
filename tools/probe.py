from pyboy import PyBoy
p=PyBoy('build/probe.gbc',window='null',sound_emulated=False)
p.set_emulation_speed(0)
p.tick(120,False)
def val(n):
 a=next(int(l.split()[2],16) for l in open('build/probe.noi') if l.startswith('DEF _'+n+' ')); return p.memory[a]+(256*p.memory[a+1] if n=='ticks' else 0)
base=val('ticks')
p.tick(600,False)
print(val('ticks')-base,val('peak'),val('lastline'),hex(p.memory[0xff4d]))
p.stop(save=False)
