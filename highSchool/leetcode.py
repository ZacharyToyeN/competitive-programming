#https://leetcode.com/problems/longest-palindrome-by-concatenating-two-letter-words/
class Solution:
    def longestPalindrome(self, words: List[str]) -> int:
        seen = []
        double = None
        inserted_doubles = {}
        total = 0
        done = False
        for word in words:
            done = False
            print("word", word)
            if (word[0] == word[1] and double == None) or (word[0] == double) and (word[1] == double):
                double = word[0]
                if word[0] in inserted_doubles
                total += 2
            else:
                done = False
                for thing in seen:
                    #print(word, seen)
                    if thing[::-1] == word:
                        #print(thing, word)
                        total += 4
                        seen.remove(thing)
                        done = True

                if done == False:
                    seen.append(word)
                print(word, seen, done)
        return total






"""
#https://leetcode.com/problems/task-scheduler/

class Solution:
    def leastInterval(self, tasks, n):
        n += 1
        tasks_list = {} # 0 = A, B = 1
        tasks_completed = {} #(task : time)
        time = 0
        for i in tasks:
            if i in tasks_list:
                tasks_list[i] += 1
            else:
                tasks_list[i] = 1
            if i not in tasks_completed:
                tasks_completed[i] = 0

        while tasks_list:
            done = False
            print("Time:", time, tasks_list )
            for task in tasks_list:
                print(task, tasks_completed[task])
                if tasks_completed[task] == 0:
                    print(task, "Completed")
                    tasks_completed[task] = n
                    time += 1
                    done = True
                    if task in tasks_list:
                        tasks_list[task] -= 1
                        if tasks_list[task] == 0:
                            tasks_list.pop(task)
                    break

            for task in tasks_completed:
                if tasks_completed[task] != 0:
                    tasks_completed[task] -= 1
            if done == False:
                time += 1
        return time
print(Solution.leastInterval(None, ["A","A","A","B","B","B"], 0))





i = "abcde"
for j in range(len(i)):
    print(j)
    print(i[:j]+i[j+1:])
x = "1222"

print(x[:0]+x[0+1:])




def isBadVersion(num):
    if num > 4:
        return True

class Solution:
    def binary_search(self, list_num, low, high):
        print("Esay")
        mid = (low + high) // 2
        if isBadVersion(mid) == True:
            print(mid)
            if isBadVersion(mid-1) == False:
                return mid
            return self.binary_search(list_num, low, mid - 1)
        return self.binary_search(list_num, mid + 1, high)


    def firstBadVersion(self, n):
        list_num = list(range(1, n))
        return self.binary_search(list_num, list_num[0], list_num[-1]) if list_num else n

print(Solution.firstBadVersion(0,8))


class Solution:
    def threeSum(nums):

        sums = []
        i,j,k = 0,1,2

        # while k < len(nums):
        #     print(i,j,k)
        #     if i == len(nums):
        #         i = 0
        #         j += 1
        #     if j == len(nums):
        #         j = 0
        #         k += 1

        while i < len(nums):
            print(i,j,k)
            if k == len(nums)-1:
                j += 1
                k = j + 1
            else:
                k += 1
            if j == len(nums)-2:
                i += 1
                j = i + 1

            if nums[i] + nums[j] + nums[k] == 0 and nums[i] != nums[j] and nums[i] != nums[k] and nums[j] != nums[k] and [nums[i], nums[j], nums[k]] not in sums:
                sums.append([nums[i], nums[j], nums[k]])
        return list(sums)
x = [-1,0,1,2,-1,-4]
print(Solution.threeSum(x))





class Solution:
    def firstMissingPositive(nums):
        pos_nums = list(i for i in range(1,len(nums)+1))
        print(pos_nums)
        for i in range(1,len(pos_nums)+1):
            print(i, i in nums)
            if i not in nums:
                return i

print(Solution.firstMissingPositive([3,4,-1,1]))"""