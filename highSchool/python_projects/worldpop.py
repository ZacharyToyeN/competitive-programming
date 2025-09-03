# World population counter

from bs4 import BeautifulSoup as bs
import requests
import re

response = requests.get(
    url = 'https://www.worldometers.info/world-population/',
)
soup = bs(response.content, 'html.parser')
text = ''
print(str(soup.find(id="maincounter-wrap").find_all()))
first = re.findall('<span class="rts-nr-int rts-nr-10e9">([0-9]+)</span>', str(soup.find(id="maincounter-wrap").find_all("span")))[0]
second = re.findall('<span class="rts-nr-int rts-nr-10e6">([0-9]+)</span>', str(soup.find(id="maincounter-wrap").find_all("span")))[0]
third = re.findall('<span class="rts-nr-int rts-nr-10e3">([0-9]+)</span>', str(soup.find(id="maincounter-wrap").find_all("span")))[0]
fourth = re.findall('<span class="rts-nr-int rts-nr-10e0">([0-9]+)</span>', str(soup.find(id="maincounter-wrap").find_all("span")))[0]

