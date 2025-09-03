# Works!!!
# So apperantly all wikipedia pages lead to Philosophy (well 97%)
# By clicking on the first link in the body text of the page

# Change log
# - Loop dectection added.
# - Crash prevention added (printing the title has changed because wikipedia html is dumb)
# https://en.wikipedia.org/wiki/Time_100:_The_Most_Important_People_of_the_Century
# https://en.wikipedia.org/wiki/Special:Random
from bs4 import BeautifulSoup
import requests
import re
OBJECTIVE = 'https://en.wikipedia.org/wiki/Philosophy' # The wikipedia page the program tries to find
ANTI_LOOP = True # Makes it not loop but will  slow the program down with + O(N) time EVERY time loop through a list
counter = 0 # How many links had to be visited to find the objective link
link = input("Enter a wikipedia url: ") # Gets user input
visited = [] # A list of all the visited links
while not link:
	print("Please enter a valid link ")
starting_link = link

while link != OBJECTIVE:
	response = requests.get(
		url = link, # Replace with user_url later
	)
	soup = BeautifulSoup(response.content, 'html.parser') # Turns into a flag objects, can use soup methods
	title = re.findall('<span class="mw-page-title-main">(.+?)</span>', str(soup.find(id="firstHeading").find_all("span"))) # Get the title of the current page
	if title: # Yes the title is different on some pages, I hate it, the reverse the id and the class FOR no good reason
		print(title[0])
	else:
		title = re.findall('>(.+)', str(soup.find(id="firstHeading")))
		if title:
			print(title[0])
		else:
			print("Couldn't find the title.")

	place = 0 # Sometimes the first link isn't in the first paragraph so I have to search throught them, this is just the indexing
	allLinks = soup.find(id="bodyContent").find_all("p") # Find all of the paragraph tags
	regex = 'href="(/wiki/.+?)" title="' # Find the links that are for wikipedia
	halfLink = ''
	while not halfLink:
		halfLink =  re.findall(regex, str(allLinks[place])) # Half of the link
		# print(halfLink)
		if halfLink:
			retry = 0 # While the link is invalid look at the next one
			while halfLink[retry][:10] == '/wiki/Help' or halfLink[retry][:11] == '/wiki/File:': # bDon't want to go to Help:IPA/Englsih or anything like it
				# the second statment is so that it doesn't go into random sound files and loose track
				retry += 1
			halfLink = [halfLink[retry]]
		place += 1

	link = "https://en.wikipedia.org" + halfLink[0] # Finishes the link
	# print(link)
	counter += 1

	if ANTI_LOOP == True:
		if halfLink[0] in visited:
			# print("e ",halfLink)
			# print("a",halfLink[0][6:])
			print(f"\n\nVisited a already visited site {halfLink[0][6:]}.\nIt's impossible to get to {OBJECTIVE} from {starting_link}.\nVisited sites: {counter}.")
			exit() # Don't want to print the 'victory statement' by breaking the while loop. could make a func instead but ehhhh.
		visited.append(halfLink[0])




print(f"It took {counter} pages to get from {starting_link} to {OBJECTIVE}")