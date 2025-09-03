import time
import random
INF = 9999999999

start = time.time(); success = 0;failures = 0;streak_fail = 0;fail_streaks = {i:INF for i in range(100000)}
for i in range(50):
    seed = random.randint(1, 100 * 100) # [0 - 100]
    if (seed <= 34.62 * 100):success += 1;streak_fail = 0
    else: failures += 1; streak_fail += 1; fail_streaks[streak_fail] = min(fail_streaks[streak_fail], failures + success) # num trials
print(f"Successes: {success} Failures: {failures} Percentage success: {success/(failures+success)}");
# print("2 in a row", fail_streaks[2], "| 3 in a row", fail_streaks[3]);
print(f"Execution time: {time.time() - start}")


# six = 0
# seven = 0
# eight = 0
# trials = 300
# nums = {i:0 for i in range(2, 13)}
# for i in range(trials):
#     tot = random.randint(1,6) + random.randint(1,6) # [1 - 6]
#     nums[tot] += 1
#     if (tot == 6): six += 1
#     if (tot == 7): seven += 1
#     if (tot == 8): eight += 1

# print(f"Six: {six} Seven: {seven} Eight: {eight}")
# print(f"Six: {six/(trials)*100}% Seven: {seven/(trials)*100}% Eight: {eight/(trials)*100}%")
# for key, val in nums.items():
#     print(f"{key} {val}")

"""
n(S) = 36
1 6
2 5
3 4
1/6

1 5
2 4
3 - 3

2 6
3 5
4 - 4
4/36 = 1/9
"""