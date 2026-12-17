"""The last lantern. Lettering and mirrored stained-glass wings on a native grid."""
import vistas
import faces

ink='101029'
pal=[
    [ink,'26214a','3e3769','7674a0'],
    [ink,'56253e','c24f46','ffa45d'],
    [ink,'1e244b','3f5894','5af6d9'],
    [ink,'a23f29','ff9a30','fff5a4'],
    [ink,'803242','eb772b','fff6ba'],
    [ink,'3e317a','8564de','dbc4ff'],
]

tower="""
.......wo.......
.......xo.......
......xoxx......
.....xxooxx.....
....xxxoxxxx....
....xoxxxoxx....
...xxoxxxoxxx...
...xoooxxxoxx...
..xxooxxxxxxxx..
..xxooxxxxxxxx..
..xxoxx.xxxxxx..
.xxxox...xxxxxx.
.xxxo..x..xxxxx.
..xx..xox..xxx..
..x..xowxx..xx..
.x..xxowxxx..xx.
...xxow.woxx....
..xxoxw.wxxxx...
.xxox.w.wxxxxx..
xxxox.w.wxxxxxx.
..oxx.w.wxxxx...
x.oxx.w.wxxxx.x.
ooxxx.w.wxxxx.oo
..oxx.w.wxxxx...
x.oxxxxxxxxxx.x.
xoooxxoooxxooox.
..xx........xx..
.xxxx......xxxx.
xxoxxx....xxoxxx
.x.w.x....x.w.x.
.x.w.x....x.w.x.
.x.w.x....x.w.x.
"""
edge="""
...oo...
...xo...
..xoxx..
.xxoxxx.
xxxoxxxx
..xoxx..
x.xx.x.x
x.xxxx.x
xoooxoox
.xx..xx.
.x.oo.x.
.x.ww.x.
.x.ww.x.
.x.ww.x.
.x.ww.x.
.x....x.
"""

letters={
'W':"""
####...###...####
.##.....#.....##.
.##....###....#..
.##....###....#..
..##...###...##..
..##..#####..#...
..##..#.###..#...
...##.#..##..#...
...##.#..##.#....
...###...####....
....##....###....
....##....##.....
....#......#.....
""",
'I':"""
#####
.###.
.###.
.###.
.###.
.###.
.###.
.###.
.###.
.###.
.###.
.###.
#####
""",
'C':"""
...######
..##...##
.##.....#
###.....#
###......
###......
###......
###......
###......
.##.....#
.###....#
..###..##
....####.
""",
'K':"""
####..###
.##...##.
.##..##..
.##..##..
.##.##...
.####....
.#####...
.##.##...
.##..##..
.##..##..
.##...##.
.##...##.
####..###
""",
'N':"""
###...###
.###...#.
.###...#.
.#.##..#.
.#.##..#.
.#..##.#.
.#..##.#.
.#..####.
.#...###.
.#...###.
.#....##.
.#....##.
###....#.
""",
'G':"""
...#####.
..##...#.
.##....#.
###....#.
###......
###......
###..####
###...##.
###...##.
.##...##.
.##...##.
..##..##.
...#####.
"""
}

# Left edge-to-centre spans. Each repeated diamond is leaded into the wing.
wing=[
(12,'xxxxx'),
(11,'xwwwoxxxx'),
(10,'xwoooowwwoxxx'),
(10,'xowxxoooowwwwoxx'),
(10,'xowwwo..xoooowwwoox'),
(11,'xowwwwox..oxxooowwwoox'),
(11,'xowwwwwwoooo..xxoowwwwwox'),
(12,'xooowwwoowwwoxx..xooowwwwox'),
(12,'xoo.xxoooowwwwooxxx.xooowwwox'),
(13,'xo..xwoxxooowwwwooxx..xooowwwox'),
(13,'xow.xwwoxxxooowwwooooxx.xoowwwoox'),
(14,'xwwxowwwoxxx..xooooowwwwox..xowwwox'),
(14,'xowxxowwwoxx.xx.xxoooooooooxx..xowwox'),
(15,'xow..xowwwox.oooox..xxooowwwowox.xowox'),
(15,'xoow.xxowwwox.owwwoooooxxxoooooowox.xwox'),
(16,'xowox.xoowwox.xwwwwwwwoooooxxooowwwo.xwox'),
(17,'xowo..xxoowwo..owwwwwwwwwwwoooxxoooowox.oxx'),
(17,'xowox.xooowwo..xowwwwwwwwwwwwwwwooooxxxo..ox'),
(18,'xowoxx.xooowo..xxoowwwwwwwwwwwwwwwwwoooxxxoxx'),
(19,'xowoxx..xxoox..xxxooowwwwwwwwwwwwwwwwwwoooxxx'),
(20,'xowooxx..xxx..xoxxxooooowwwwwwwwwwwwwwwwwwooxxx'),
(21,'xoowwwoox...xxowoxxxxxoooowwwwwwwwwwwwwwwwwwooxx'),
(22,'xxowwwwwoooxxxowwwwooxxxxxoooowwwwwwwwwwwwwwwoxx'),
(24,'xxoowwwoooox.xowwwwwwwooxxxxoooooowwwwwwwwwwooxx'),
(26,'xxxooooooxx..xowwwwwwwwwooxxxxxooooooooooooooxxx'),
(28,'x..xxxxxx..xoxxowwwwwwwwwwooxxxx.....xxxxxxxxx'),
(29,'xooowwwoox.xxxoxxowwwwwwwwwwoooooxxxxxxooxxx'),
(30,'xowwwwwwwox.xxowoxxxoowwwwwwwwwwwoooowwwoxx'),
(31,'xxoowwwoooox..owwwooxxxoowwwwwwwwwwwwwooxx'),
(33,'xxooooxxxx..xowwwwwwoooxxxxoooowwwwooxxxx'),
(35,'xxxx...xxoo.xxxoowwwwwwwwoooxxxxxxxxxxx'),
(37,'xxxxoowwwoxx..xxooowwwwwwwwwooooowwxx'),
(36,'xoowwwwwwoxx..xx..xxoowwwwwwwwwwooxx'),
(35,'xowwwwooox..xxowoxx..xxooowwwwooxxx'),
(34,'xoowwoox..xxooowwwoox..xxxxxxxxxxx'),
(33,'xowooox..xowooxxooowwoxx..xwwwwoxx'),
(32,'xowoxx..xowooxxx.xxowwwoox.xoowoxx'),
(32,'xwox..xxowoxx..xx..xoowwwox.xooxx'),
(31,'xwox.xoowwo..xowwox.xoowwwox.xoxx'),
(31,'xox.xxowwo..xowwwox.xoowwwox..xx'),
(30,'xox.xxowwo..xowwoox.xoowwwoxx.xx'),
(30,'xox.xoowwo..xoooxx..xowwwoox..x'),
(30,'xox.xoowwox..xx....xowwwox..xx'),
(30,'xwo.xxoowwoox...xxoowwwox.xx'),
(30,'xwo..xxoowwwwooooowwwoox.xx'),
(30,'xwwox..xxxooooowwwwoox.xx'),
(31,'xowwoxx..xxxxxxxxxx..xx'),
(31,'xowowoooxxx.......xx'),
(32,'xoox..xowwwwwwwxxx'),
(33,'xwwwoxx..xxxxxox'),
(34,'xowwo.xxxx..xx'),
(35,'xooo.x...xxx'),
(35,'xwoox.xxx'),
(35,'xwooxx'),
(35,'xwox'),
(35,'xox'),
(35,'ox'),
(35,'x')
]

head=[
(70,'xxx'),
(69,'xwwox'),
(69,'xowox'),
(70,'xxoox'),
(73,'xox'),
(74,'xox'),
(75,'xox'),
(76,'xox'),
(71,'x....xxxx'),
(70,'xox.xowwwx'),
(70,'xwoxoowwww'),
(70,'xowoowwwww'),
(69,'.xowwwoxxxo'),
(68,'..xowox...xx'),
(68,'.xowox..ww..'),
(68,'.xowox..ww..'),
(68,'.xowox..ww..'),
(68,'.xowox..ww..'),
(68,'..xowox....x'),
(68,'...xoowxxxxo'),
(68,'..xoowwwwwww'),
(68,'.xowwwoowwww'),
(68,'..xxoowwwwoo'),
(68,'....xowwwwwo'),
(68,'...xoxxoooxx'),
(68,'..xox.xwwwwo'),
(68,'...x..xowwoo'),
(68,'......xxxxxx'),
(68,'.....xowwwwo'),
(68,'.....xoooooo'),
(68,'......xxxxxx'),
(68,'......xowwwo'),
(68,'.......xoooo'),
(68,'........xxxx'),
(68,'.........xwo'),
(68,'..........xo'),
(68,'...........x')
]


def title(pic):
    pic.pal=pal
    bitmap=[['.']*160 for _ in range(112)]
    attrs=[[0]*20 for _ in range(14)]
    def px(x,y,c,p):
        assert 0<=x<160 and 0<=y<112,(x,y)
        if p==3 and attrs[y//8][x//8]!=3:
            for j in range(y//8*8,y//8*8+8):
                bitmap[j][x//8*8:x//8*8+8]=['.']*8
        bitmap[y][x]=c
        attrs[y//8][x//8]=p
    def mirror(x,y,c,p):
        px(x,y,c,p)
        px(159-x,y,c,p)
    def stamp(x,y,s,p):
        for j,row in enumerate(s.strip().splitlines()):
            for i,c in enumerate(row):
                if c!='.': mirror(x+i,y+j,c,p)
    for y in range(64):
        for x in range(80):
            c='.' if y<8 else ('x' if y<32 else 'o')
            if (x*57+y*35)%133==2:c='w'
            mirror(x,y,c,0)
    for x,y in [(52,7),(28,9),(21,38),(57,58),(43,3),(8,14),(69,63),(25,57)]:
        for d in [-2,-1,0,1,2]:mirror(x,y+d,'w',0)
        for d in [-1,1]:mirror(x+d,y,'w',0)
    # An uninterrupted dark field behind the amber glass.
    for y in range(8,72):
        for x in range(8,80):
            if (x//8>=y//8-1 and (y<48 or x>=32)) or (y<32 and x>58):
                mirror(x,y,'.',3)
    for x,y in [(8,37),(24,45),(48,59)]:
        stamp(x,y,tower,2)
    for x,y in [(0,18),(0,34),(0,50),(16,50),(40,60),(61,59)]:
        stamp(x,y,edge,2)
    for y,(x,s) in enumerate(wing):
        # Lead into the shoulders.
        if 18<=y<=29 and x+len(s)<74:
            s=s.ljust(74,'o' if 20<=y<=27 else 'x')
        for i,c in enumerate(s):mirror(x+i,y+10,c,3)
    for y,(x,s) in enumerate(head):
        for i,c in enumerate(s):mirror(x+i,y+17,c,3)

    # A few copper motes in the negative space under the wings.
    for x,y in ((42,66),(58,55),(64,62),(70,57),(75,65),(66,51)):
        mirror(x,y,'o',3)
    # Cut capitals with a one-pixel ochre shadow and alternating serif heights.
    def word(offset,shadow):
        specs=[(3,29),(35,8),(46,14),(62,13),(78,29),(110,8),(121,16),(140,16)]
        for (left,width),ch in zip(specs,'WICKWING'):
            glyph=letters[ch].strip().splitlines()
            h=30 if ch=='W' else 23
            top=75 if ch=='W' else 78
            for y in range(h):
                for x in range(width):
                    if glyph[13*y//h][len(glyph[0])*x//width]!='#':continue
                    c='x' if shadow else ('w' if (y%h)*10//h in (0,1,2,3,4,8) else 'o')
                    px(left+x+offset,top+y+offset,c,4)
    for y in range(72,112): bitmap[y]=['.']*160
    word(1,True)
    word(0,False)
    for x in range(6,74):
        mirror(x,108,'x' if x<28 else 'o',4)
    for y,row in enumerate(['...w...','..owo..','.owwwo.','owwwwwo','.owwwo.','..owo..','...w...']):
        for x,c in enumerate(row): px(76+x,105+y,c,5)
    # Author closed eyelids as a four-tile replacement, with fixed bank zero.
    shut=[row[72:88] for row in bitmap[24:40]]
    for j in range(7,11):
        for i in (4,5,10,11):
            shut[j][i]='.'
    for i in (3,4,5,10,11,12):
        shut[9][i]='w'
    pic.reserve('\n'.join(''.join(row) for row in shut))
    for y,row in enumerate(attrs):
        for x,p in enumerate(row):
            s='\n'.join(''.join(r[x*8:x*8+8]) for r in bitmap[y*8:y*8+8])
            pic.place(x,y,s,p)
    vistas.install(pic)
    faces.install(pic)
    vistas.secret(pic)
