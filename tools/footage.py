"""Record a spoiler-light selection of unmodified frames and APU samples.

Run from the project root after make. Requires ffmpeg and the pilot dependencies.
The editor retains the whole first room, then cuts to later encounters.
"""
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory
from pilot import Pilot, ROM, PLAY, LOOT, STORY, VAULT
from PIL import Image

class Camera(Pilot):
    recording = False

    def tick(self, buttons=(), n=1):
        for _ in range(n):
            super().tick(buttons, 1)
            if self.recording:
                self.video.write(self.gb.screen.ndarray.tobytes())
                self.tape.write(self.gb.sound.ndarray[:800].tobytes())
                self.length += 1

    def film(self, directory):
        self.length = 0
        with (directory/'screen').open('wb') as self.video, (directory/'audio').open('wb') as self.tape:
            self.recording = True
            self.tick((), 145)
            self.press('a')
            self.tick((), 88)
            self.press('a')
            assert self.state == PLAY
            while self.depth < 12:
                if self.state == PLAY:
                    depth = self.depth
                    self.recording = depth in (0,1,4,7,9,11)
                    start = self.length
                    while self.state == PLAY:
                        self.room_frame()
                        if self.read('cleared') and depth > 0 and self.read('age') > 15:
                            self.recording = False
                        if depth in (7,9,11) and self.length-start >= 260:
                            self.recording = False
                        if self.frames > 15000:
                            raise RuntimeError('controller stalled')
                    print('Room', depth+1, self.length-start)
                elif self.state == LOOT:
                    self.recording = self.depth == 0
                    if self.recording:
                        self.tick((), 92)
                    self.loot()
                else:
                    self.recording = False
                    assert self.state in (STORY, VAULT), self.state
                    self.press('a')

        duration=self.length/60
        print('Duration', duration)
        run(['ffmpeg','-loglevel','error','-y',
             '-f','rawvideo','-pixel_format','rgba','-video_size','160x144','-framerate','60',
             '-i',directory/'screen','-f','s8','-ar','48000','-ac','2','-i',directory/'audio',
             '-vf','scale=960:864:flags=neighbor','-c:v','libx264','-crf','15',
             '-pix_fmt','yuv420p','-af',f'highpass=f=36,volume=5,alimiter=limit=0.89,afade=t=out:st={duration-.65}:d=0.65',
             '-c:a','aac','-b:a','160k','-movflags','+faststart','build/wickwing.mp4'],check=True)

def gallery():
    cells=['title','room-01','shop','boss-7','room-07','phase-8']
    board=Image.new('RGB',(3*164+4,2*148+4),(12,12,30))
    for i,cell in enumerate(cells):
        with Image.open('build/screens/'+cell+'.png') as shot:
            board.paste(shot,(4+i%3*164,4+i//3*148))
    board.resize((board.width*3,board.height*3),Image.Resampling.NEAREST).save('docs/screens.png')

if __name__=='__main__':
    gallery()
    with TemporaryDirectory(dir='build') as tmp:
        p=Camera(ROM)
        try:
            p.film(Path(tmp))
        finally:
            p.close()
