"""Native source projections, not emulator screenshots. Requires Pillow."""
from PIL import Image
import make
import title
import stone
import actors

def export(im,name):
    im.save(f'build/{name}.png')
    im.resize((im.width*4,im.height*4),Image.Resampling.NEAREST).save(f'build/{name}-4.png')

def render(pic,n):
    im=Image.new('RGB',(160,144))
    for k,(idx,attr) in enumerate(zip(pic.map[n],pic.attr[n])):
        tile=pic.tiles[idx+160*(1 if attr&8 else 0)]
        pal=pic.pal[attr&7]
        for y in range(8):
            for x in range(8):
                i=(tile[y*2]>>(7-x)&1)+2*(tile[y*2+1]>>(7-x)&1)
                rgb=make.rgb(pal[i])
                im.putpixel((k%20*8+x,k//20*8+y),tuple((rgb>>s&31)*255//31 for s in (0,5,10)))
    return im

def cel(im,s,x,y,p):
    for j,row in enumerate(make.cel(s)):
        for i,c in enumerate(row):
            if c!='.':
                col=actors.palette[p]['.xow'.index(c)]
                im.putpixel((x+i,y+j),tuple(bytes.fromhex(col)))

def run():
    for b in range(4):
        p=make.Picture(stone.palettes[b%3])
        if b==3:
            title.title(p)
            export(render(p,0),'opening')
            export(render(p,1),'vistas')
            export(render(p,2),'secret')
            for idx,k in enumerate((69,70,89,90),1):p.map[0][k]=idx
            export(render(p,0),'blink')
            continue
        stone.arena(p,b)
        for n in range(3):
            p.n=n
            p.place(3,6,[stone.pillar,stone.friezes.obelisk,stone.friezes.crystal][b],3)
            p.place(13,11,[stone.pillar,stone.friezes.obelisk,stone.friezes.crystal][b],3)
            p.place(10,7,[stone.thorn,stone.friezes.coals,stone.friezes.shards][b],4)
            im=render(p,n)
            cel(im,actors.hero[1],65,91,0)
            cel(im,actors.foes[b*4],116,42,1+b*2)
            cel(im,actors.foes[b*4+3],31,100,2+b*2)
            export(im,f'arena{b}{n}')
    im=Image.new('RGB',(160,176),(44,50,81))
    for i,s in enumerate(actors.hero):
        cel(im,s,9+21*i,5,0)
    for i,s in enumerate(actors.foes):
        cel(im,s,9+21*(i//2),25+(i%2)*20,1+i//2)
    for i,s in enumerate(actors.rest):
        cel(im,s,9+21*i,65,1+i)
    cel(im,actors.talons,117,5,0)
    for i,s in enumerate(make.guardians.bosses):
        cel(im,s,5+(i//2)*50,90+(i%2)*36,[3,1,5][i//2])
    export(im,'cast')

if __name__=='__main__':run()
