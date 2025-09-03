def convert_binary_str(binary_str):
    # given a string for a binary number similar to "1011010"
    # return an integer that is the decimal representation of this number
    # "10" -> 2
    # "110" -> 6
    total = 0
    for count, num in enumerate(binary_str):
        if num == "1":
            total += 2**(len(binary_str) - count - 1)
    return total




def lcp_2(word_lst):
    """
    finds the longest common prefix among a list of strings
    lcp_2(["apple", "app", "appetizer", "apparently"]) -> "app"
    lcp_2(["gym", "gyros"]) -> "gy"
    lcp_2(["ham", "hamster"]) -> "ham"
    lcp_2(["football", "ball"]) -> ""

    """
    # challenge from Dan:
    # don't iterate through the loop to find the shortest!
    output = ''
    shortest = word_lst[0]
    for word in word_lst[1:]:
        if len(word) < len(shortest):
            shortest = word

    # shortest now holds the shortest word/
    # when we iterate through each word in the list
    # we need to make sure not to exceed character position len(shortest)-1

    for count, char in enumerate(shortest):
        for word in word_lst:
            if word[count] != char:
                return output
        output += char
    return output


# find the largest common prefix between two words
def lcp(w1, w2):
    output = ''
    shortest = None
    if len(w1) > len(w2):
        shortest = len(w2)
    else:
        shortest = len(w1)

    for i in range(shortest):
        if w1[i] == w2[i]:
            output += w1[i]
        else:
            return output
    return output


if __name__ == "__main__":

    expected = "app"
    actual = lcp_2(["apple", "app", "appetizer", "apparently"])
    if (actual == expected):
        print("PASS")
    else:
        print("FAIL")


