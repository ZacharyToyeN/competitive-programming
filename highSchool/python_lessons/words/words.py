"""
def compareString(s1, s2):
    if(len(s1) < len(s2)):
        return -1
    elif (len(s2) < len(s1)):
        return 1
    else return 0
"""

# Ya know it works only like half the time but that's ok
# use your "binary search" approach to find the list of words that start with a particular prefix
def find_words_starting_with(list_of_words, prefix): # basic binary search
    prefix_place = 0
    left = 0
    right = len(list_of_words)
    mid = len(list_of_words) // 2
    mid_fix = 1 # To fix the midd value if the prefix is longer than the word
    while prefix_place < len(prefix):
        breaking_time = False
        while left < right: # assume prefix is 1 letter
            #print("While", prefix, left, right, mid)
            mid_fix = 1 # Resest the fixing
            while prefix_place > len(list_of_words[mid]): # Bug, where it just increases forever
                print("Fixing",prefix_place, list_of_words[mid])
                if mid_fix > 0: # Flipflops to make sure that there isn't any on both sides
                    mid_fix = (abs(mid_fix) + 1) * -1
                else:
                    mid_fix = abs(mid_fix) + 1
                if mid > len(list_of_words) or mid < 0:
                    breaking_time = True
                    return None # There are no solutions
            if breaking_time == True:
                break
            print(prefix[prefix_place], list_of_words[mid][prefix_place], ord(prefix[prefix_place]) > ord(list_of_words[mid][prefix_place]))
            if ord(prefix[prefix_place]) < ord(list_of_words[mid][prefix_place]):
                right = mid
                mid = (left + right) // 2
            elif ord(prefix[prefix_place]) > ord(list_of_words[mid][prefix_place]):
                print("Before", left,mid)
                left = mid
                mid = (left + right) // 2
                print("after",left,mid, "right", right)
            elif ord(prefix[prefix_place]) == ord(list_of_words[mid][prefix_place]):
                break # then we know that mid is in the range
        left = mid
        right = mid

        while True: # Use break statements instead of try and except
            if left - 1 <= 0:
                left = 0
                break
            if len(list_of_words[left - 1]) < prefix_place - 1:
                break
            if len(list_of_words[left - 1]) < prefix_place or list_of_words[left - 1][prefix_place] != prefix[prefix_place]:
                break
            left -= 1

        while True: # Use break statements instead of try and except
            if right + 1 >= len(list_of_words):
                right = len(list_of_words)
                break
            if len(list_of_words[right + 1]) < prefix_place + 1:
                break
            if len(list_of_words[right + 1]) < prefix_place or list_of_words[right + 1][prefix_place] != prefix[prefix_place]:
                break
            right += 1

        mid = (left + right) // 2
        print(left,right,mid)
        prefix_place += 1
    return list_of_words[left:right]

"""
    left = 0
    right = len(list_of_words)
    mid = len(list_of_words) // 2
    while left < right: # assume prefix is 1 letter
        if ord(prefix[0]) < ord(list_of_words[mid][0]):
            right = mid
            mid = (left + right) // 2
        elif ord(prefix[0]) > ord(list_of_words[mid][0]):
            left = mid
            mid = (left + right) // 2
        elif ord(prefix[0]) == ord(list_of_words[mid][0]):
            break # then we know that mid is in the range
    leftmost = mid
    rightmost = mid
    while list_of_words[leftmost - 1][0] == prefix[0]: # No edge case for a because of the random letters above it
        leftmost -= 1
    if prefix[0] != 'z': # Edge case needed for z so no out of range errors
        while list_of_words[rightmost + 1][0] == prefix[0]:
            rightmost += 1
    else:
        rightmost = len(list_of_words)
    return list_of_words[leftmost:rightmost]
"""

# NEED HELP
# Doesn't include the prefix itself if the prefix is a valid word
# Crashes instead of returning a "Doesnt exist" if there are no words that start with the prefix
# It's kinda slow to load the Trie, can I make it faster without touching or getting within 10 feet of c or c++?
class trieNode:
    # Trie node class
    def __init__(self, value = None, is_end_of_word = False):
        self.value = value
        self.children = [None]*26 # Less memory, using ord and numbers
        self.is_end_of_word = is_end_of_word # is_end_of_word is True if node represent the end of the word


class trieTree:

    def __init__(self):
        self.root = trieNode(None)


    def cti(self, char): # Char To Index
        return ord(char) - ord('a') # Assuming all lowercase


    def itc(self, idex): # Index To Char
        return chr(idex + ord('a'))


    def insert(self, word):
        word_len = len(word)
        place = self.root
        for level in range(word_len):
            if place.children[self.cti(word[level])] == None: # Guard Clause how?
                place.children[self.cti(word[level])] = trieNode(word[level])
            place = place.children[self.cti(word[level])]

        place.is_end_of_word = True


    def insert_all(self, word_list):
        for word in word_list:
            self.insert(word)


    def find_start_with(self, prefix, place):
        for letter in prefix:
            if place.children[ord(letter) - ord('a')] == None:
                return None
            place = place.children[ord(letter) - ord('a')]
        return place

        # Now place is the starting place

    # fetch the list of all words that begin with a particular prefix
    def crawl_all(self, node, word, list_of_words): # incomplete is a list that has all imcomplete
        for child in node.children:
            if child == None:
                continue
            unfinished = word + child.value
            if child.is_end_of_word == True:
                list_of_words.append(unfinished)
            self.crawl_all(child, unfinished, list_of_words)
        return list_of_words

            # incomplete = [word + 'letter' for word in incomplete] # needs to go somewhere else
            # return find_word(place.childern[letter], incomplete)

    def getTotalNumOfCharacters(self):
        return self.numberOfNodes(self.root)


    def numberOfNodes(self, place):
        counter = 1 # add 1 for this node
        # for each of the children calculate the number
        for child in place.children:
            if child != None:
               counter += self.numberOfNodes(child)
        return counter

    def getWordsThatStartWith(self, prefix):
        output = []
        beginning_node = self.find_start_with(prefix, self.root)
        if beginning_node is None:
            return output
        elif beginning_node.is_end_of_word:
            output.append(prefix)
        return self.crawl_all(beginning_node, prefix, output)


    def number_of_words(self, place):
        counter = 0
        if place.is_end_of_word == True:
            counter += 1

        for child in place.children:
            if child != None:
                counter += self.number_of_words(child)
        return counter

    def getNumOfWords(self):
        return self.number_of_words(self.root)

    #TODO: give a rate of efficiency based on input out of 1-10
    def getCompressionRate(self, place):
        return self.getNumOfWords() / self.numberOfNodes()
        pass


# Words from https://github.com/dwyl/english-words
def main():

    """
    with open('/workspaces/104638755/python_lessons/words/cleaner_words.txt', "w") as f:
        to_sort = []
        for l in all_lines:
            cleaned_word = re.sub('[\W_0-9]+', '', l)
            if cleaned_word:
                to_sort.append(cleaned_word)
        to_sort = sorted(to_sort)
        for word in to_sort:
            f.write(word.lower())
            f.write('\n')"""

    with open('/workspaces/104638755/python_lessons/words/cleaner_words.txt', "r") as f:
        clean_lines = [_.strip() for _ in f.readlines()]
        clean_lines = sorted(clean_lines)
    trie = trieTree()
    trie.insert_all(clean_lines)
    Numwords = trie.getNumOfWords()
    print("Number of words", Numwords)
    print("Number of nodes",trie.getTotalNumOfCharacters())

    # reverse_words = [x[::-1] for x in all_lines]
    while True:
        start_with = input("Starts with: ")
        if not start_with.isalpha():
            print("Invalid! ")
            continue
        #print("Did you mean ", find_words_starting_with(clean_lines, start_with))
        print(trie.getWordsThatStartWith(start_with))



if __name__ == "__main__":
    main()