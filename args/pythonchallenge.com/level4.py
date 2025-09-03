# http://www.pythonchallenge.com/pc/def/linkedlist.html goes to php
# http://www.pythonchallenge.com/pc/def/linkedlist.php
# We have to follow websites to other websites based on text, it's a linkedlist :(

# Code to get text from website yoinked from https://stackoverflow.com/questions/328356/extracting-text-from-html-file-using-python
from urllib.request import urlopen
from bs4 import BeautifulSoup

# It says to go to 400 in becaseu it's unending
def linked_website(url, depth = 0):
    html = urlopen(url).read()
    soup = BeautifulSoup(html, features="html.parser")
    for script in soup(["script", "style"]):
        script.extract()    # rip it out
    text = soup.get_text()

    if depth == 400:
        return text

    number = text.split()[5]
    next_url = 'http://www.pythonchallenge.com/pc/def/linkedlist.php?nothing=' + str(number)
    print(text)
    return linked_website(next_url, depth + 1)


first_url = "http://www.pythonchallenge.com/pc/def/linkedlist.php?nothing=12345"
print(linked_website(first_url))

# The program crashes at 66831
# This is because the text is peak.html not a nothing, this is the answer
"""
url = "http://www.pythonchallenge.com/pc/def/linkedlist.php?nothing=12345"
html = urlopen(url).read()
soup = BeautifulSoup(html, features="html.parser")

# kill all script and style elements
for script in soup(["script", "style"]):
    script.extract()    # rip it out

# get text
text = soup.get_text()
number = text.split()[5] # Text is always formated 'and the next nothing is [5 digit number]'
print(text)
"""