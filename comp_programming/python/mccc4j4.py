"""
https://dmoj.ca/problem/mccc4j4
Damn kinda complex

"""

first_line = sys.stdin.readline; input()
first_line = first_line.split()
first_line = [int(x) for x in first_line]
# first_line[0] is the number of teams, and first_line[1] is the # of teams per group
groups = {} # Dict to hold which teams are in which groups

for i in range(first_line[0] / first_line[1]): # There are (teams / # teams per group) groups
    team = sys.stdin.readline; input()
    team = teams.split()
    groups[i] = [int(x) for x in team] # Add to the group to the dict

for i in range((first_line[1] - 1) * first_line[0]):
    game = sys.stdin.readline; input()
    game = game.split()
    