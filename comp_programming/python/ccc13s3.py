# Done
# https://dmoj.ca/problem/ccc13s3
# 4 teams
# 6 games
# Win +=3points, tie += 1 point, lose = 0p
# Checking 3 times the cases for 0 games, seems sus (729 (3^6) vs  243 3^5)
import sys
import copy
input = sys.stdin.readline
T = int(input()) # Marked team
G = int(input()) # Number of games played
possible_games = [(1,2),(1,3),(1,4),(2,3),(2,4),(3,4)]
points = [0 for _ in range(5)] # Not using the 0th index

for game in range(G):
    # Ft = first team, St = second team, Ftp = first teams points, Stp = second teams points
    Ft, St, Ftp, Stp = tuple(map(int, input().split()))
    if Ftp > Stp:
        points[Ft] += 3
    elif Ftp == Stp:
        points[Ft] += 1
        points[St] += 1
    else:
        points[St] += 3
    possible_games.remove(tuple(sorted([Ft,St])))

def check_wins(possible_game, points, team, index = 0):
    if index >= len(possible_game):
        print("TALLY")
        for i in range(5):
            if points[team] <= points[i] and i != team:
                print(points, i)
                return 0
        print("Win", points)
        return 1
    wins = 0

    t1, t2 = possible_game[index]
    # w = points of each team if t1 wins, t is if they tie, and l is a lose by t1
    points[t1] += 3
    wins += check_wins(possible_game, points, team, index + 1)

    points[t1] -= 3
    points[t1], points[t2] = points[t1] + 1, points[t2] + 1
    wins += check_wins(possible_game, points, team, index + 1)

    points[t1], points[t2] = points[t1] - 1, points[t2] - 1
    points[t2] += 3
    wins += check_wins(possible_game, points, team, index + 1)

    points[t2] -= 3

    return wins

num_wins = check_wins(possible_games, points, T)
print(points)
print(num_wins)

# 3
# 4
# 1 3 5 7
# 3 4 8 0
# 2 4 2 2
# 1 2 5 5

# OUTPUT:
# 9

# 3
# 3
# 1 3 7 5
# 3 4 0 8
# 2 4 2 2

# NEW TEST CASE
# 3
# 4
# 1 3 5 7
# 3 4 8 8
# 2 4 1 1
# 1 2 1 3
"""
import sys
import copy
input = sys.stdin.readline
T = int(input()) # Marked team
G = int(input()) # Number of games played
possible_games = [(1,2),(1,3),(1,4),(2,3),(2,4),(3,4)]
points = [0 for _ in range(5)] # Not using the 0th index

for game in range(G):
    # Ft = first team, St = second team, Ftp = first teams points, Stp = second teams points
    Ft, St, Ftp, Stp = tuple(map(int, input().split()))
    if Ftp > Stp:
        points[Ft] += 3
    elif Ftp == Stp:
        points[Ft] += 1
        points[St] += 1
    else:
        points[St] += 3
    possible_games.remove(tuple(sorted([Ft,St])))

def check_wins(possible_game, points, team):
    wins = 0
    if not possible_game:
        # print("Nope")
        for i in range(5):
            # print("i",i)
            if points[team] < points[i]:
                return 0
        return 1
    for i in range(len(possible_game)):
        # print("G", i, possible_game)
        if not possible_game:
            break
        t1, t2 = possible_game[0]

        # w = points of each team if t1 wins, t is if they tie, and l is a lose by t1
        w,l,t = points.copy(), points.copy(), points.copy()
        possible_game.pop(0)
        temp = copy.deepcopy(possible_game)
        print("pos game",possible_game)
        w[t1] += 3
        t[t1], t[t2] = t[t1] + 1, t[t2] + 1
        l[t2] += 3
        print("Check for tie",w,t,l)
        print(temp)
        wins += check_wins(temp, w, team)
        wins += check_wins(temp, l, team)
        wins += check_wins(temp, t, team)
        print("Wins:",wins)
    return wins

num_wins = check_wins(possible_games, points, T)
print(num_wins)

# 3
# 4
# 1 3 5 7
# 3 4 8 0
# 2 4 2 2
# 1 2 5 5

# OUTPUT:
# 9

"""