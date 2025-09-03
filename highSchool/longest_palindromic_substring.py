import time

class Solution:
    def longestPalindrome(self, s: str) -> str:
        longest = s[-1]
        for i in range(len(s)):
            j = 1
            while i-j >= 0 and i + j < len(s) and s[i-j] == s[i+j]:
                if 2*j+1 > len(longest):
                    longest = s[i-j:i+j+1]
                j += 1
            
            l = 1
            while i - l >= 0 and i + l-1 < len(s) and s[i-l] == s[i+l-1]:
                if 2*l > len(longest):
                    longest = s[i-l:i+l]
                l += 1
                
        return longest

start_time = time.time()
print(f"Longest: {Solution.longestPalindrome('?','a')}")
stop_time = time.time()
print("--- %s seconds ---" % (stop_time - start_time))


"""
class Solution:
    def longestPalindrome(self, s: str) -> str:
        longest = ''
        for count,character in enumerate(s):
            for char in range(len(s)-count):
                if s[char:len(s)-count] == s[char:len(s)-count][::-1] and len(s[char:len(s)-count]) > len(longest):
                    longest = s[char:len(s)-count]
        return longest


start_time = time.time()
print(f"Longest: {Solution.longestPalindrome('?','banana')}")
stop_time = time.time()
print("--- %s seconds ---" % (stop_time - start_time))



class Solution:
    def longestPalindrome(self, s: str) -> str:
        #test = [s[char:len(s)-count] for count, character in enumerate(s) for char in range(len(s)-count) if s[char:len(s)-count] == s[char:len(s)-count][::-1] ]
        
        all_sub_strings = [[s[char:len(s)-count] for char in range(len(s)-count) if s[char:len(s)-count] == s[char:len(s)-count][::-1]] for count, character in enumerate(s)]
        print(all_sub_strings)
        # PUT
        #   longest = ''
        #   if element == element[::-1] and len(element) >= len(longest):
        #       longest = element
        # in all_sub_strings
        longest = ''
        for string in all_sub_strings:
            for element in all_sub_strings:
                if element == element[::-1] and len(element) >= len(longest):
                    longest = element
        return longest





class Solution:
    def longestPalindrome(self, s: str) -> str:
        longest = ''
        for count,character in enumerate(s):
            for char in range(len(s)-count):
                print(s[char+count:len(s):-1], s[char+count:len(s):-1])
                if s[char:len(s)-count] == s[char:len(s)-count:-1] and len(s[char:len(s)-count]) > len(longest):
                    longest = s[char:len(s)-count]
        return longest
print(f"Longest: {Solution.longestPalindrome('?','banana')}")"""