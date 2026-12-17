"""Quiet stone mosaics. Half-patterns scored into the paving."""
def mirror(s):
    rows=s.strip().splitlines()
    return '\n'.join(row+row[::-1] for row in rows)

# Double bell with a scalloped skirt.
bell=mirror("""
ooooooooooooooooooooooxx
ooooooooooooooooooooxxww
oooooooooooooooooooxwwoo
ooooooooooooooooooxwoxxx
oooooooooooooooooxwoxxoo
ooooooooooooooooxwoxxooo
oooooooooooooooxwoxxooox
ooooooooooooooxwoxxooxxw
oooooooooooooxwoxxooxwoo
ooooooooooooxwoxxooxwoxx
oooooooooooxwoxxooxxoxww
ooooooooooxwoxxooxoxxwww
oooooooooxwoxxooxxxwwwwo
ooooooooxwoxxooxxwwwooox
oooooooxwoxxooxwwoooxxxx
ooooooxwoxxooxwwooxxooww
oooooxwoxxooxwoxxxoowwoo
ooooxwoxxooxwoxxoowwooox
oooxwoxxooxwoxxowwoooxxx
ooxwoxxooxwoxxowwooxxxxx
oxwoxxooxwoxxowwooxxoooo
xwoxxooxwoxxowwooxxoowww
woxxooxwoxxowwooxxoowwxx
oxxooxwoxxowwooxxoowwxxo
oxxooxwoxxowwooxxoowwxxo
woxxooxwxxowwooxxoowwxxo
xwoxxooxxxowwooxxxoowwxx
oxwoxxooxxowwooxxoxoooww
ooxwoxxoxowwooxxxooxoooo
oooxwoxoxowwooxxxoooxxxx
ooooxwxxowwooxxxxooxxooo
oooooxwxwwwooxxxoxxoooww
ooooooxwooxxxxxxxoooowww
oooooooxxxxxxxxxxxxxxxxo
ooooooooxwoowwwwwwwwwwww
oooooooooxxxxxxxxxxxxxxx
ooooooooooxwoxxooxxxooww
oooooooooooxwoxxoooxxoow
ooooooooooooxwoxxoooxxoo
oooooooooooooxwoxxoooxxx
ooooooooooooooxwoxxooooo
oooooooooooooooxwoxxoooo
ooooooooooooooooxwoxxooo
oooooooooooooooooxwoxxoo
ooooooooooooooooooxwoxxx
oooooooooooooooooooxwwoo
ooooooooooooooooooooxxww
ooooooooooooooooooooooxx
""")
moth=mirror("""
oooooooooooooooo
oooooooooxxoooox
oooooooooxwxooxw
xxooooooooxwxxxo
wwxxoooooooxwxxo
xxwwxxooooooxwxx
woxxwwxxoooooxxx
wwoxxxwwxxooxxow
wwwooxxxwwxxowwx
owwwwooxxxwxowxx
xoowwwwooxxxwxxx
xxxoowwwwooxwxow
ooxxxoowwwoowxow
oowoxxxoowwoxwxx
oxowwoxxxoowxwwx
oxxoowwoxxxxoxxo
ooxxxoowwwooxxww
ooowwxxoowwxoxxx
oooxowwxxxwwxoxw
ooxwoxxoooxxwxxw
oxwooxwoowoxwxox
oxwoxwoxxwoxxwxx
oxwowxooxowxxoxw
oxwoxxwwoxwxxoxw
oxwooxxxowxxooxx
ooxwoooowxxoooxw
oooxwwwwxxooooxw
oooxxxxxxoooooox
ooxwoxooooooooox
ooxoxooooooooooo
oooxoooooooooooo
oooooooooooooooo
""")
eye=mirror("""
ooooooooooooooox
oooooooxooooooxw
ooooooxwxooooxwo
ooooooxoxoooxwox
oooooooxoooxwoxw
ooxoooooooxwoxwo
oxwxoooooxwoxwoo
ooxoooooxwoxwooo
oooooooxwoxwooxx
ooooooxwoxwoxxww
oooooxwoxwoxwwoo
ooooxwoxxxxwooxx
oooxwoxxxowooxoo
ooxwoxxowwooxoox
oxwoxxowwooxooxw
xwoxxowwooxxoxwx
xwoxxowwooxxoxwx
oxwoxxowwooxooxw
ooxwoxxowwooxoox
oooxwoxxxowooxoo
ooooxwoxxxxwooxx
oooooxwoxwoxwwoo
ooooooxwoxwoxxww
oooooooxwoxwooxx
ooxoooooxwoxwooo
oxwxoooooxwoxwoo
ooxoooooooxwoxwo
oooooooxoooxwoxw
ooooooxoxoooxwox
ooooooxwxooooxwo
oooooooxooooooxw
ooooooooooooooox
""")

kiln=mirror("""
ooooooooooooooox
oxxoooooooooooxw
oxwxxooooooooxwo
ooxwwxxooooooxwo
oooxowwxxoooxwox
oooxxowwwxxoxwox
ooooxxowwwwxxwox
oooooxxowwwxwoxw
ooxxooxxowwxwoxw
ooxwxooxxowxwoxw
ooxwwxooxxxwooxw
ooxowooxxxxxxoxw
ooxowxxwwooxxoxw
ooxwoxxxwwooxxow
oxwoxoxxxwwooxow
oxwoxoooxxwwoxow
xwwxoooooxxwwxow
xxwxxowoooxxwxow
xwwxxowwxooxxxow
xwoxxxwwwooxxxow
xwoxooxowwwoxxow
oxwooxxoowwooxow
oxwwoxxxoowwoxoo
ooxwwoxxxoowwoxo
oooxwwoxxxoowwox
ooooxwwoxxxoowwo
oooooxwwoxxxooww
ooooooxwwooxxoow
oooooooxxwwooxxo
oooooooooxxwwoxx
oooooooooooxxwwx
oooooooooooooxxx
""")
leaf=mirror("""
ooooooooooooooox
ooooooooooooooxw
ooxooooooooooxwo
ooxxooooooooxwox
ooxwxxoooooxwoxx
ooxowwxxooxwoxxo
ooxxowwwxxwoxxow
oooxxowwwwoxxoww
ooooxxowwoxxowwx
oooooxxowoxowwxx
ooooooxxoxxowwxo
ooxxoooxxxoowwxo
ooxwxxoooxowwxxo
ooxowwxxoxowwxoo
ooxxowwwxxowwxoo
oooxxowwwxowwxoo
ooooxxowwwxowwxo
oooooxxowwwxowxo
oxxoooxxowwwxoxx
oxwxxooxxowwwxox
oxowwxxooxxowwxo
ooxxowwxxooxxowx
oooxxowwwxxooxxo
ooooxxowwwwxxoox
oooooxxowwwwwxxo
oooooooxxowwwwwx
oooooooooxxowwwo
oooooooooooxxoww
oooooooooooooxxo
ooooooooooooooox
ooooooooooooooox
ooooooooooooooox
""")

# Transitions and corner details.
ledge="""
xxxxxxxx
oxoooooo
wowwwwww
owoooooo
oooooooo
oooooooo
oooooooo
oooooooo
"""
edge="""
xowooooo
xowooooo
xowooooo
xowooooo
xowooooo
xowooooo
xowooooo
xowooooo
"""
knot="""
xxxxxxxxxxxxxxxx
xwoooooxooooooxw
xoxxxxxoxxxxxxxo
xoxwwxoxoxwwwwwo
xoxwoxwwwxoooooo
xoxxxwoxwwwwwwww
xooxwoxoxxoxxxxx
xxoxxxoxoxwoxooo
xooxwoxoxoxwoxoo
xoxxxwoxoxoxwoxo
xoxwoxwwxoooxwox
xoxwoxoxoooooxwo
xoxwoxoxooooooxw
xoxwoxoxooooooox
xxowoxoxoooooooo
xwoowxoxoooooooo
"""
weave="""
xxxxxxxx
wxooooox
ooxxxxxx
owwwwwww
oooooooo
wwwwwwww
xxxxxxxx
oooooooo
"""
band="""
xwowowxo
xxowowxo
xoxwowxo
xoxwowxo
xoxwowxo
xoxwowxo
xoxwowxo
xxowowxo
"""
star="""
oooxwooo
oooxwooo
ooxwwxoo
xxwxxwxx
wwwxxwww
ooxwwxoo
oooxwooo
oooxwooo
"""
shadow="""
........
xxxxxxxx
xxxxxxxx
oxxxxxxx
oxxxxxxx
xooooooo
wooooooo
oooooooo
"""
shard="""
xwwwoooo
wooooooo
ooooooox
ooooooxw
oooooxwo
ooooxwoo
oooxwooo
ooxwoooo
"""
flare="""
wxxxxxxw
oxooooxo
ooxwwxoo
oowxxwoo
oooxwooo
oooooooo
oooooooo
oooooooo
"""
chain="""
oooxxooo
ooxwwxoo
oxoxxoxo
oxwxxwxo
ooxwwxoo
oooxxooo
oooxxooo
oooxxooo
"""

def flipy(s):
    return '\n'.join(reversed(s.strip().splitlines()))


def floor(pic,b,n):
    p=pic.place
    # The three nave plans vary paving and encircling bands as well as crests.
    simple=n==0
    cap=ledge if simple else weave
    side=edge if simple else band
    base=4 if simple else 5
    end=16 if simple else 15
    for x in range(1,19):
        p(x,base,cap,1)
        p(x,end,flipy(cap),1)
        if not simple:
            p(x,4,shadow,0)
            p(x,16,flipy(shadow),0)
    for y in range(base+1,end):
        p(1,y,side,1)
        p(18,y,side,1,True)
    for x in (1,17):
        p(x,base,knot,1,x==17)
        p(x,end-1,flipy(knot),1,x==17)
    if n==1:
        for x in (3,16):
            for y in range(6,15): p(x,y,chain,0)
            for y in (7,10,13): p(x,y,star,1)
    if n==2:
        for x in (4,5,14,15):
            for y in (6,11): 
                for j in range(4): p(x,y+j,shard,0,x in [5,14])
        for x in (4,5,14,15):p(x,10,star,0)
    if n==0:
        for x in (3,4,5,6,13,14,15,16):
            for y in (7,13): p(x,y,flare,0)
    sign=([leaf,kiln,eye][b],moth,bell)[n]
    k=len(sign.strip().splitlines())//16
    p(10-k,10-k,sign,0)
