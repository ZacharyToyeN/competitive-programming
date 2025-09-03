# Sliding window

total_trees = int(input())
trees = list(map(int, input().split()))
increasing_window = 1
max_increase = 1
decreasing_window = 1
max_decrease = 1
last_tree = 1
for i in range(1, len(trees)):

    if trees[i] > trees[i - 1]:
        increasing_window += 1
        if increasing_window > max_increase:
            max_increase = increasing_window
    else:
        increasing_window = 1
    if trees[i] < trees[i - 1]:
        decreasing_window += 1
        if decreasing_window > max_decrease:
            max_decrease = decreasing_window
    else:
        decreasing_window = 1
print(max_increase)
print(max_decrease)