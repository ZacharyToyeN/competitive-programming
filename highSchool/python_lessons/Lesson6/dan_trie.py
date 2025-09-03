


class Trie:
    def __init__(self, val=None):
        self.value = val
        self.children = {}
        self.is_word = False

    def insert(self, word):
        if len(word) == 0:
            self.is_word = True

        first_char = word[0]
        if self.children.get(first_char) is not None:
            # we already have our child subtree
            self.children[first_char].insert(word[1:])
        else:
            # we don't have the subtrie
            newTrie = Trie(word[0])
            newTrie.insert(word[1:])
            self.children[first_char] = newTrie






if __name__ == '__main__':
    our_trie = Trie()
    our_trie.insert("go")
    our_trie.insert("god")
    our_trie.insert("godlike")
    our_trie.insert("good")
    our_trie.insert("girl")
    our_trie.insert("girdle")

    print('haha')



