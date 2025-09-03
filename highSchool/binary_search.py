
def binary_search(list_num, target, low, high):
    if low > high:
        return "Target not in list"
    print(list_num[low:high])
    mid = (low + high) // 2
    #mid = (list_num[0] + list_num[-1])//2
    if target == list_num[mid]:
        return mid

    elif target > list_num[mid]:
        return binary_search(list_num, target, mid+1,high)
    else:
        return binary_search(list_num, target, low, mid-1)

arr = [27, 29, 37, 56, 61, 77, 81, 102, 106, 154, 170, 179, 196, 202, 210, 244, 253, 276, 336, 343, 370, 404, 472, 482, 487, 509, 515, 516, 593, 596, 613, 630, 637, 672, 704, 738, 740, 748, 796, 816, 847, 874, 876, 878, 934, 941, 954, 970, 988]
x = 630
print(binary_search(arr, x, 0, len(arr)-1))