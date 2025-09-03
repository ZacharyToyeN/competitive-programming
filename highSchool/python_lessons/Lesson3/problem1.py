# write a program that finds the longest increasing sequence in a list of numbers
# in case of a tie, return first seq
# [1, 12, 13] -> [1,12,13]
# [3,-2,1] -> [3]
# [] -> []
# [1,2,3,1,2,3,4,1,2] -> [1,2,3,4]









# [1, 12, 13] -> [1,12,13]
# [3,-2,1] -> [3]
# [] -> []
# [1,2,3,1,2,3,4,1,2] -> [1,2,3]
def longest_seq (num_list):
    if not num_list:
        return num_list

    prev_num = num_list[0]
    output, temp = [], [prev_num]
    i = 1
    while i < len(num_list):
        this_one = num_list[i]
        previous = num_list[i - 1]

        if this_one > previous:
            temp.append(this_one)
        else:
            temp = [this_one]

        if len(temp) > len(output):
            output = temp

        i += 1
    return output
    """
        if len(output) < len(temp):
            output, temp = temp, []
        i += 1
    return output
    """

    # for number in num_list[1:]:
    #     if number > prev_num:
    #         output.append(last_num)
    #         prev_num = number



print(longest_seq([1,2,3,5,2,3,23,2,3,4,5,6,7,8,9]))