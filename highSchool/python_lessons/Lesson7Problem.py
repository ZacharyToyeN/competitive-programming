"""
2n people
make a round robin with a schedule where each day everyone plays
no one can play twice in 1 day

2n people
n games per day
2n - 1 total days


012345

01  23  45

day 1 schedule:
(0,1)
(2,3)
(4,5)



day 2:
(0,2)
(1,4)
(3,5)

day 3:
(0, 3)
(1, 2)



[(0, 1), (0, 2), (0, 3), (0, 4), (0, 5), (1, 2), (1, 3), (1, 4), (1, 5), (2, 3), (2, 4), (2, 5), (3, 4), (3, 5), (4, 5)]
    |                                                                       |                                       |
            |                                               |                                               |
                    |                       |

def rf(arr, used, schedule, NUM_PLAYERS):
    if len(used) == NUM_PLAYERS:
        return schedule
    for game in arr:
        if game[0] not in used and game[1] not in used:

            pos_sol = rf(arr.copy().remove(game), used.copy().extend([game[0], game[1]]),schedule.copy().append(game), NUM_PLAYERS)
            if pos_sol == None:
                # sorry this didn't work
                pass
            else:
                return pos_sol
    return None

print(rf(games, [], [], players))


"""





#players = int(input("How many players? "))

# Arr =
# Used = players that have player already
# schedule = The current
#
"""
def rf(arr, used, schedule, NUM_PLAYERS):
    if len(used) == NUM_PLAYERS:
        return schedule
    for game in arr:
        if game[0] not in used and game[1] not in used:
            first_param = arr.copy()
            first_param.remove(game)
            second_param = used.copy()
            second_param.extend([game[0], game[1]])

            third_param = schedule.copy()
            third_param.append(game)

            pos_sol = rf(first_param, second_param, third_param, NUM_PLAYERS)
            if pos_sol == None:
                # sorry this didn't work
                pass
            else:
                return pos_sol
    return None



players = 10
games = []
schedule  = []

for i in range(players):
    for j in range(i + 1, players):
        games.append((i, j))
print(games)

for day in range(players - 1):
    todays_games = rf(games, [], [], players)
    schedule.append(todays_games)
    for game in todays_games:
        games.remove(game)

for idx, schedule in enumerate(schedule):
    print(f'schedule for week {idx + 1} is as follows:')
    for scheduled_game in schedule:
        print(scheduled_game)

"""


# Time to optimize
#players = int(input("How many players? "))
players = 10
games = []
schedule  = []
# Arr = meetings we still have to do
# Used = players that have player already
# schedule = The current
# It can't double backtrack, not sure how i broke it. . .
def rf(arr, used, schedule, NUM_PLAYERS):
    print("NEXT STEP", arr, sorted(used), schedule, NUM_PLAYERS)

    if len(used) == NUM_PLAYERS:
        return schedule

    i = 0
    while (i<len(arr)):
        game = arr[i]
        if game[0] not in used and game[1] not in used:
            arr_before_change = arr.copy()
            arr_removed = arr.pop(i)
            used_before_change = used.copy()
            used.extend([game[0], game[1]])
            schedule_before_change = schedule.copy()
            schedule.append(game)


            # dirty debugging shenanigans:
            # if schedule == [(0, 6), (1, 7), (2, 4)]:
            #     print('test')


            pos_sol = rf(arr, used, schedule, NUM_PLAYERS)
            if pos_sol == None:
                arr.insert(i, arr_removed)
                used = used[:-2]
                used.pop(len(used)-1)
                """
2n people
make a round robin with a schedule where each day everyone plays
no one can play twice in 1 day

2n people
n games per day
2n - 1 total days


012345

01  23  45

day 1 schedule:
(0,1)
(2,3)
(4,5)



day 2:
(0,2)
(1,4)
(3,5)

day 3:
(0, 3)
(1, 2)



[(0, 1), (0, 2), (0, 3), (0, 4), (0, 5), (1, 2), (1, 3), (1, 4), (1, 5), (2, 3), (2, 4), (2, 5), (3, 4), (3, 5), (4, 5)]
    |                                                                       |                                       |
            |                                               |                                               |
                    |                       |

def rf(arr, used, schedule, NUM_PLAYERS):
    if len(used) == NUM_PLAYERS:
        return schedule
    for game in arr:
        if game[0] not in used and game[1] not in used:

            pos_sol = rf(arr.copy().remove(game), used.copy().extend([game[0], game[1]]),schedule.copy().append(game), NUM_PLAYERS)
            if pos_sol == None:
                # sorry this didn't work
                pass
            else:
                return pos_sol
    return None

print(rf(games, [], [], players))


"""





#players = int(input("How many players? "))

# Arr =
# Used = players that have player already
# schedule = The current
#
"""
def rf(arr, used, schedule, NUM_PLAYERS):
    if len(used) == NUM_PLAYERS:
        return schedule
    for game in arr:
        if game[0] not in used and game[1] not in used:
            first_param = arr.copy()
            first_param.remove(game)
            second_param = used.copy()
            second_param.extend([game[0], game[1]])

            third_param = schedule.copy()
            third_param.append(game)

            pos_sol = rf(first_param, second_param, third_param, NUM_PLAYERS)
            if pos_sol == None:
                # sorry this didn't work
                pass
            else:
                return pos_sol
    return None



players = 10
games = []
schedule  = []

for i in range(players):
    for j in range(i + 1, players):
        games.append((i, j))
print(games)

for day in range(players - 1):
    todays_games = rf(games, [], [], players)
    schedule.append(todays_games)
    for game in todays_games:
        games.remove(game)

for idx, schedule in enumerate(schedule):
    print(f'schedule for week {idx + 1} is as follows:')
    for scheduled_game in schedule:
        print(scheduled_game)

"""


# Time to optimize
#players = int(input("How many players? "))
players = 10
games = []
schedule  = []
# Arr = meetings we still have to do
# Used = players that have player already
# schedule = The current
# It can't double backtrack, not sure how i broke it. . .
def rf(arr, used, schedule, NUM_PLAYERS):
    print("NEXT STEP", arr, sorted(used), schedule, NUM_PLAYERS)

    if len(used) == NUM_PLAYERS:
        return schedule

    i = 0
    while (i<len(arr)):
        game = arr[i]
        if game[0] not in used and game[1] not in used:
            arr_before_change = arr.copy()
            arr_removed = arr.pop(i)
            used_before_change = used.copy()
            used.extend([game[0], game[1]])
            schedule_before_change = schedule.copy()
            schedule.append(game)


            # dirty debugging shenanigans:
            if schedule == [(0, 6), (1, 7), (2, 4)]:
                print('test')


            pos_sol = rf(arr, used, schedule, NUM_PLAYERS)
            if pos_sol == None:
                arr.insert(i, arr_removed)
                # used = used[:-2]
                used.pop(len(used) -1)
                used.pop(len(used) - 1)
                # schedule = schedule[:-1]
                schedule.pop(len(schedule) - 1)

                if arr == arr_before_change and used == used_before_change and \
                    schedule == schedule_before_change:
                    print('EVERYTHING GOOD')
                else:
                    print('PROBLEM')

                print("BACKTRACKED", arr, sorted(used), schedule, NUM_PLAYERS)
                # sorry this didn't work
            else:
                arr.insert(i, arr_removed)
                return pos_sol
        i += 1


    # for counter, game in enumerate(arr):
    #     if game[0] not in used and game[1] not in used:
    #         arr_removed = arr.pop(counter)
    #         used.extend([game[0], game[1]])
    #         schedule.append(game)

    #         pos_sol = rf(arr, used, schedule, NUM_PLAYERS)
    #         if pos_sol == None:
    #             arr.append(arr_removed)
    #             used = used[:-2]
    #             schedule = schedule[:-1]
    #             print("BACKTRACKED", arr, sorted(used), schedule, NUM_PLAYERS)
    #             # sorry this didn't work
    #             pass
    #         else:
    #             return pos_sol
    return None

for i in range(players):
    for j in range(i + 1, players):
        games.append((i, j))

print(games)

for day in range(players - 1):
    todays_games = rf(games, [], [], players)
    schedule.append(todays_games)
    print(todays_games)
    for game in todays_games:
    #   print("\n",game, games)
        if game in games:
            games.remove(game)

for idx, schedule in enumerate(schedule):
    print(f'schedule for week {idx + 1} is as follows:')
    for scheduled_game in schedule:
        print(scheduled_game)
print(games)


