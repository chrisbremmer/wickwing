"""Make a GB Studio 4.3.2 engine plugin for Wickwing's native loop.
Use inside a disposable blank color Adventure project."""
import os
from pathlib import Path
from shutil import copyfile
app = Path(os.environ.get('STUDIO_APP',Path.home()/'Library/Application Support/modretro-chromatic/toolchain/.local/vendor/gb-studio/appData'))
root = Path('build/studio')
assert (root/'project.gbsproj').is_file()
engine = root/'plugins/wick/engine'
(engine/'include').mkdir(parents=True,exist_ok=True)
(engine/'engine.json').write_text('{"version":"4.3.0-e1","fields":[],"sceneTypes":[]}')
# The game has its own actors, APU driver and scene loop. Do not allocate
# a second instance of these pools or attach the stock interrupt handlers.
stock = app/'engine/gbvm/src'
for src in stock.rglob('*'):
 if src.suffix in ('.c','.s'):
  path = engine/'src'/src.relative_to(stock)
  path.parent.mkdir(parents=True,exist_ok=True)
  path.write_text('extern void main(void);\n' if src.suffix=='.c' else '; Native loop in main.c\n')
for folder in [Path('src'),Path('build')]:
 for src in folder.iterdir():
  if src.suffix=='.h': copyfile(src, engine/'include'/src.name)
  if src.suffix=='.c': copyfile(src,engine/'src'/src.name)
# Unused, generated state pointer tables and boot script reference stock
# fields even though main never calls the VM. Keep their ABI local to preview.
(engine/'src/studio.c').write_text("""#include <gb/gb.h>
uint16_t adv_dash_deadzone,adv_push_delay_frames,adv_turn_acc,fade_frames_per_step,adv_walk_vel,adv_run_acc,adv_vel_x,adv_vel_y,adv_knockback_vel_x,adv_knockback_vel_y,adv_dash_mask,adv_dec,adv_dash_ready_frames,adv_dash_dist,adv_walk_acc,adv_run_vel,adv_dash_active,adv_dash_frames,adv_next_state,adv_knockback_frames,fade_style;
void adventure_init(void) BANKED {}
void adventure_update(void) BANKED {}
void logo_init(void) BANKED {}
void logo_update(void) BANKED {}
""")
(engine/'src/core/gb/flasher_s.s').write_text('.globl __start_save\n')
