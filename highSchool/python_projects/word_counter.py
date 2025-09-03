# Goal: User inputs a url, then it uses matplolib to return a bar/pie graph of how often each word/letter is used
# I want to prove to myself that the second most used word is used about 1/2 as the most used word and the third most
# used word is 1/3 as used and the most used word . . . . 4th -> 1/4, 5th 1/5
# CS50 VSCODE DOESN'T RUN MATPLOTLIB USE
# https://trinket.io/embed/python3/a5bd54189b
 
from bs4 import BeautifulSoup
from urllib.request import Request, urlopen # Lets me send a url request
import matplotlib.pyplot as plt
import numpy as np
import re


user_url = input("Enter a url: ") # Input
url = Request(
    url = user_url,
    headers = {'User-Agent': 'Mozilla/5.0'}
)

page = urlopen(url) # Sends the url request
html_bytes = page.read() # Unformatted, with new lines being "\n"
html = html_bytes.decode("utf-8") # decodes/ Formats the text
soup = BeautifulSoup(html, "html.parser").get_text().replace("\n\n", "\n") # Parser through all the html, (removing it)
# print(soup)
regexed = re.sub("\ns*\n", "", soup) # Removes all extra white space
fixed = re.sub("[^A-Za-z\n ]", "", soup)
# print(regexed) # Prints text
words = [word.lower() for word in re.split("[\n ]", fixed) if word != '']
total_words = len(words)
word_count = {}
# Text has taken
longest_word_len = -1
# Create dictonary
for word in words:
    if len(word) > longest_word_len:
        longest_word_len = len(word)
    if word in word_count:
        word_count[word] += 1
    else:
        word_count[word] = 1

# Sort dictonary
sorted_words = sorted(word_count.items(), key=lambda x: x[1], reverse = True)
print(sorted_words)
print(f"The longest word was {longest_word_len} letters long, or I can't count beep boop")
for word in sorted_words[:50]:
    print(word[0].ljust(longest_word_len + 1).title(), word[1])


# Matplotlib stuff

word = [i[0] for i in sorted_words]
appearances = [i[1] for i in sorted_words]

# Figure Size
if len(sorted_words) <= 50:
  fig, ax = plt.subplots(figsize =(16, 9))
elif len(sorted_words) <= 150: # Words overlap when the size is too small and there are too many words
  fig, ax = plt.subplots(figsize =(32, 18))
else: # too big, just show top 50
  fig, ax = plt.subplots(figsize =(16, 9))
  word = word[:50]
  appearances = appearances[:50]

# Horizontal Bar Plot
ax.barh(word, appearances)

# Remove axes splines
for s in ['top', 'right']:
    ax.spines[s].set_visible(False)

# Remove x, y Ticks
ax.xaxis.set_ticks_position('none')
ax.yaxis.set_ticks_position('none')

# Add padding between axes and labels
ax.xaxis.set_tick_params(pad = 5)
ax.yaxis.set_tick_params(pad = 10)

# Add x, y gridlines
ax.grid(visible = True, color ='grey',
        linestyle ='-.', linewidth = 0.5,
        alpha = 0.2)

# Show top values
ax.invert_yaxis()


# Add Plot Title
ax.set_title('Number of appearances of each word on a website',
             loc ='left', )
plt.xlabel("Number of appearances")
plt.ylabel("Word")

# Show Plot
plt.show() # block=False
input('image failed to show, skill issue')
