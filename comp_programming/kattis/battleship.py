for _ in range(int(input())):
    w, h, n = map(int, input().split())
    map1 = [list(input()) for i in range(h)]
    map2 = [list(input()) for i in range(h)]
    shots = [list(map(int, input().split())) for i in range(n)]
    ships1 = sum(i.count("#") for i in map1)
    ships2 = sum(i.count("#") for i in map2)

    turn = 1
    for x, y in shots:
        if turn == 1:
            if map2[~y][x] == "#":
                map2[~y][x] = "_"
                ships2 -= 1
                if ships2 == 0:
                    turn = 2
            else:
                turn = 2
        else:
            if map1[~y][x] == "#":
                map1[~y][x] = "_"
                ships1 -= 1
                if ships1 == 0:
                    turn = 1
            else:
                turn = 1
            if turn == 1 and (ships1 == 0 or ships2 == 0):
                break
    if ships1 == 0 and ships2 == 0:
        print("draw")
    elif ships1 == 0:
        print("player two wins")
    elif ships2 == 0:
        print("player one wins")
    else:
        print("draw")