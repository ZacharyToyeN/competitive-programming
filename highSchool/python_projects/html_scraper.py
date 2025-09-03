# A basic web scraper which takes a url and prints the html elements
# TEST SITE: http://olympus.realpython.org/profiles/dionysus
from urllib.request import urlopen # Lets me send a url request

url = input("Enter a url: ") # Input
page = urlopen(url) # Sends the url request
html_bytes = page.read() # Unformatted, with new lines being "\n"
html = html_bytes.decode("utf-8") # decodes/ Formats the text
print(html) # Prints html

# Finding different parts of the html
while True:
    html_element = input("Enter a html element: ") # Input
    if html_element.lower() == "please exit this program":
        break
    indexing = html.find(html_element)
    print(f"The first occurrenc of {html_element} is at {indexing} in {url}.\n")
