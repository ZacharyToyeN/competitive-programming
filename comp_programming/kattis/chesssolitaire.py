def pos(n):
    return (ord(n[0]) - ord("A"),int(n[1]))

NMOVES = [[-2,-1],[-2,1],[2,-1],[2,1],[-1,-2],[-1,2],[1,-2],[1, 2]]
RMOVES = [[1,0],[-1,0],[0,1],[0,-1]]
BMOVES = [[1,1],[-1,-1],[-1,1],[1,-1]]
OMNIMOVES = RMOVES + BMOVES

n, m = list(map(int, input().split()))
pieces = []
for i in range(m):
    pieces.append(input().split())

def valid(x, y):
    return x >= 0 and y >= 0 and x < n and y < n

def moves(piece):
    vMoves = []
    pieceVal = pieces[piece][0]
    if (pieceVal == "N"):
        for cx, cy in NMOVES:
            nx, ny = pos(pieces[piece][1])
            nx += cx; ny += cy
            if(not valid(nx, ny)): continue
            i=0
            for p in pieces:
                if p == pieceVal: pass
                if((nx, ny) == pos(p[1])):
                    vMoves.append(i)
                i+=1

    if(pieceVal == "B"):
        for cx, cy in BMOVES:
            nx, ny = pos(pieces[piece][1])
            nx += cx; ny += cy
            done = False
            while (valid(nx, ny) and not done):
                i = 0
                for p in pieces:
                    if p == pieceVal: pass
                    if((nx, ny) == pos(p[1])):
                        vMoves.append(i)
                        done = True
                        break
                    i +=  1
                nx += cx; ny += cy
    
    if(pieceVal == "R"):
        for cx, cy in RMOVES:
            nx, ny = pos(pieces[piece][1])
            nx += cx; ny += cy
            done = False
            while (valid(nx, ny) and not done):
                i = 0
                for p in pieces:
                    if p == pieceVal: pass
                    if((nx, ny) == pos(p[1])):
                        vMoves.append(i)
                        done = True
                        break
                    i += 1
                nx += cx; ny += cy

    if(pieceVal == "Q"):
        for cx, cy in OMNIMOVES:
            nx, ny = pos(pieces[piece][1])
            nx += cx; ny += cy
            done = False
            while (valid(nx, ny) and not done):
                i=0
                for p in pieces:
                    if p == pieceVal: pass
                    if((nx, ny) == pos(p[1])):
                        vMoves.append(i)
                        done = True
                        break
                    i+=1
                nx += cx; ny += cy

    if(pieceVal == "K"):
        for cx, cy in OMNIMOVES:
            nx, ny = pos(pieces[piece][1])
            nx += cx; ny += cy
            if(not valid(nx, ny)): continue
            i = 0
            for p in pieces:
                if p == pieceVal: pass
                if((nx, ny) == pos(p[1])):
                    vMoves.append(i)
                i+=1
    return vMoves

# print(pieces)
# for i in range(n): print(moves(i))
def allMoves():
    # print("pieces:", pieces)
    mvs = []
    for i in range(m): 
        for j in moves(i):
            mvs.append([i, j])
    # print("all moves are:",mvs)
    return mvs

def s(c):
    return (ord(c[0])-ord("A")+1)*10+int(c[1])

def print():
    for i in range(n):
        for j in range(n):
            for piece in pieces:
                if(s(piece[1]) == (i, j)):
                    print(piece[0])
                else: print(". ")

def back(ans, first = False): # the moves array is getting fricked :(
    global m
    if(len(pieces) == 1): 
        print("one piece left",pieces)
        return ans

    # mvs = allMoves()
    if (len(allMoves()) == 0): 
        print("no moves left",pieces)
        return None
    # print(mv)
    # if(first): mvs.sort(key=lambda x: s(pieces[x[0]][1]))
    print(ans, allMoves(), pieces)
    for mv in sorted(allMoves(), key=lambda x: s(pieces[x[0]][1])):
        # print("mvs ",mvs, "this mv is ",mv)
        moving = pieces[mv[0]]
        removed = [pieces[mv[1]][0],pieces[mv[1]][1]]
        ans.append(moving[0] + ": " + moving[1] + " -> " + removed[1])

        pieces[mv[1]][0] = moving[0]
        toRemove = pieces[mv[1]]
        pieces.remove(moving)
        m-=1
        a = back(ans)
        print("a=",a)
        if(a): 
            print("returns here", a)
            return a
        m+=1
        # print("before rmed:",removed, "toRm:", toRemove,"pieces:", pieces)
        pieces.remove(toRemove)
        pieces.append(moving)
        pieces.append(removed)
        # print("isnow",pieces)
        ans = ans[:-1]
        # print("pos mvs",mvs)
        

b = back([], True)
for i in b:
    print(i)

