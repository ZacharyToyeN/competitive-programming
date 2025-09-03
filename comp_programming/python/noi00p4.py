# https://dmoj.ca/problem/noi00p4
# Trie problem
# How many nodes are in the trie after making it
# 8/10 has memory issuses
"""
import sys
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


    def getTotalNumOfCharacters(self):
        return self.numberOfNodes(self.root)


    def numberOfNodes(self, place):
        counter = 1 # add 1 for this node
        # for each of the children calculate the number
        for child in place.children:
            if child != None:
               counter += self.numberOfNodes(child)
        return counter


if __name__ == "__main__":
    # with open('/workspaces/104638755/python_lessons/words/cleaner_words.txt', "r") as f:
    #     clean_lines = [_.strip() for _ in f.readlines()]
    #     clean_lines = sorted(clean_lines)
    # Get input

"""

# https://dmoj.ca/problem/noi00p4
# Trie problem
# How many nodes are in the trie after making it
# 90/100 i just cant
import sys
class trieNode:
    # Trie node class
    def __init__(self, value = None, is_end_of_word = False):
        __slots__ = "value", "children"
        self.value = value
        self.children = {} # Less memory, using ord and numbers
        self.is_end_of_word = is_end_of_word # is_end_of_word is True if node represent the end of the word


class trieTree:
    def __init__(self):
        self.root = trieNode()

    def insert(self, word):
        node = self.root
        for letter in word:
            code_point = ord(letter)
            if code_point not in node.children:
                node.children[code_point] = trieNode()

            node = node.children[code_point]
        node.is_end_of_word = True #this serves as a signal that it is a word

    def insert_all(self, word_list):
        for word in word_list:
            self.insert(word)


    def getTotalNumOfCharacters(self):
        return self.numberOfNodes(self.root)


    def numberOfNodes(self, place):
        counter = 1 # add 1 for this node
        # for each of the children calculate the number
        for child in place.children.values():
            if child != None:
               counter += self.numberOfNodes(child)
        return counter


if __name__ == "__main__":
    # Get input
    #all_data = sys.stdin.read().split('\n')[:-1] # Uncomment this for the solution
    all_data = ['A','AN','ASP','AS','ASC','ASCII','BAS','BASIC', ''][:-1]
    all_data = [_.lower() for _ in all_data]
    trie = trieTree()
    trie.insert_all(all_data)
    print(trie.getTotalNumOfCharacters())