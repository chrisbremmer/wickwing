"""Assemble the illustrated cartridge data. Run python3 art/make.py from the project root."""
from pathlib import Path

import actors
import stone
import guardians
import title


def rgb(c):
    return sum((int(c[2*i:2*i+2],16)>>3)<<(5*i) for i in range(3))


def palette(p):
    assert all(len(group)==len(set(map(rgb,group)))==4 for group in p), "palette collapse"
    return [rgb(c) for g in p for c in g]


def cel(s):
    lines=s.strip().splitlines()
    assert len(lines)%8==0 and len(lines[0])%8==0, lines
    for line in lines:
        assert len(line)==len(lines[0]),(len(line),line,lines)
    return lines


def bits(t):
    return bytes(sum((('.xow'.index(c)>>b)&1)<<(7-i) for i,c in enumerate(row))
                 for row in t for b in (0,1))


def cut(lines,x,y,h=8):
    return [r[x:x+8] for r in lines[y:y+h]]


def obj(s):
    lines=cel(s)
    assert len(lines)%16==0, "object height"
    return b''.join(bits(cut(lines,x,y,16)) for y in range(0,len(lines),16)
                    for x in range(0,len(lines[0]),8))


def numbers(seq):
    return '{\n'+',\n'.join(','.join(map(str,seq[i:i+20])) for i in range(0,len(seq),20))+'\n}'


def array(seq):
    return '{'+',\n'.join(map(numbers,seq))+'}'


class Picture:
    def __init__(self,pal):
        self.n=0
        self.pal=pal
        self.tiles=[bytes(16)]
        self.map=[[0]*360 for _ in range(3)]
        self.attr=[[0]*360 for _ in range(3)]

    def reserve(self,s):
        lines=cel(s)
        for y in range(0,len(lines),8):
            for x in range(0,len(lines[0]),8):
                self.tiles.append(bits(cut(lines,x,y)))

    def place(self,x,y,s,p,flip=False):
        lines=cel(s)
        assert 0<=p<6 and 0<=x<=20-len(lines[0])//8 and 0<=y<=18-len(lines)//8
        if flip: lines=[r[::-1] for r in lines]
        for j in range(0,len(lines),8):
            for i in range(0,len(lines[0]),8):
                v=bits(cut(lines,i,j))
                if v not in self.tiles: self.tiles.append(v)
                k=self.tiles.index(v)
                offset=20*(y+j//8)+x+i//8
                assert k<416 and 0<=offset<360
                self.map[self.n][offset]=k if k<160 else k-160
                self.attr[self.n][offset]=p|(0 if k<160 else 8)

    def encode(self):
        assert len(self.pal)==6 and len(self.tiles)<=416
        assert all(len(row)==360 for row in self.attr+self.map)
        return ',\n'.join([numbers(palette(self.pal)),array(self.map),array(self.attr),
                           numbers(b''.join(self.tiles[:160])),numbers(b''.join(self.tiles[160:]) or bytes(1))])


header="""// Produced by art/make.py
#pragma once
#include <stdint.h>

typedef struct {
    uint16_t pal[24];
    uint8_t map[3][360],attr[3][360],tiles[160*16],extra[256*16];
} Picture;

extern const uint8_t obj0[2048],obj1[2048];
extern const uint16_t objpal[32];
extern const Picture pic0,pic1,pic2,pic3;
extern const Picture * const pics[4];
"""


def generate():
    dest=Path("build")
    dest.mkdir(exist_ok=True)
    slash=cel(actors.swing)
    snd='\n'.join(''.join(r) for r in zip(*slash))
    claws='\n'.join(''.join(r) for r in zip(*cel(actors.talons)))
    sheet=(actors.hero+actors.foes+[actors.swing,snd]+actors.effects+
           actors.rest+[actors.talons,claws,actors.needle_v])
    a=b''.join(map(obj,sheet))
    b=b"".join(map(obj,guardians.bosses))
    # Keep fixed offsets in render.c honest even if an asset edits cleanly.
    widths=[16]*18+[8]*4+[16]*8+[8]
    assert len(sheet)==len(widths) and len(actors.palette)==8
    for art,width in zip(sheet,widths):
        rows=cel(art)
        assert len(rows)==16 and len(rows[0])==width
    assert len(guardians.bosses)==6
    assert all(len(cel(s))==len(cel(s)[0])==32 for s in guardians.bosses)
    assert len(a)==114*16 and len(b)==96*16
    (dest/'picobj.c').write_text(f"""#pragma bank 6
#include "pictures.h"
const uint8_t obj0[2048]={numbers(a)};
const uint8_t obj1[2048]={numbers(b)};
const uint16_t objpal[32]={numbers(palette(actors.palette))};
const Picture * const pics[4]={{&pic0,&pic1,&pic2,&pic3}};
""")
    for i in range(4):
        pic=Picture(stone.palettes[i%3])
        if i==3: title.title(pic)
        else: stone.arena(pic,i)
        (dest/f'pic{i}.c').write_text(f"""#pragma bank {i+7}
#include "pictures.h"
const Picture pic{i}={{
{pic.encode()}
}};
""")
        print(f"Picture {i}: {len(pic.tiles)}/416")
        # Double-buffered transitions reuse the title extension as a
        # permanent menu atlas. Arenas replace only nonblank bank-zero tiles.
        assert pic.tiles[0] == bytes(16)
        if i==3:
            for v in (1,2):
                assert all((a&8) or t==0 for a,t in zip(pic.attr[v],pic.map[v]))
        if i<3:
            assert len(pic.tiles)<=160
            for v in range(3):
                for x in (1,7,12,18):
                    for y in (2,3):
                        idx=y*20+x
                        assert pic.map[v][idx]==17+(y-2) and pic.attr[v][idx]==4
    eyes=(69,70,89,90)
    assert all(pic.attr[0][k]==3 for k in eyes), "eye tiles must stay in bank zero"
    frames={
        'EYES_OPEN':[pic.map[0][k] for k in eyes], 'EYES_SHUT':[1,2,3,4],
        'FLAME_A':[17,18], 'FLAME_B':[19,20], 'FLAME_C':[21,22]
    }
    # Emit the Make target only after all assets validate.
    (dest/'pictures.h').write_text(header+''.join(
        '#define '+name+' {'+','.join(map(str,tiles))+'}\n'
        for name,tiles in frames.items()))


if __name__=='__main__':
    generate()
