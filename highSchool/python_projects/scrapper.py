# Scrap amazon for products
# Can't because api requests or something

from bs4 import BeautifulSoup
import requests
import re
# link = "https://www.amazon.ca/dp/B00005UP2P/ref=s9_acsd_al_ot_c2_x_1_i?pf_rd_m=A3DWYIK6Y9EEQB&pf_rd_s=top-slot-4&pf_rd_r=F0VP9FYS8T89XD26T1CM&pf_rd_t=0&pf_rd_p=30b9f169-ed18-40af-af6d-136a965da435&pf_rd_i=gf-events--Home-gift-guide"
# link = "https://www.amazon.ca/JBL-PartyBox-Encore-Mic-Built/dp/B0CN1VGV7V?ref_=Oct_d_onr_d_6916844011_0&pd_rd_w=MRIUn&content-id=amzn1.sym.151eec7f-15ff-4d2d-8211-d3b9acfb1b48&pf_rd_p=151eec7f-15ff-4d2d-8211-d3b9acfb1b48&pf_rd_r=SCV12409MJBMP0ZZ87P8&pd_rd_wg=idFuw&pd_rd_r=f2cb0374-d696-455d-9549-4a226655a215&pd_rd_i=B0CN1VGV7V&th=1"
# link = "https://www.amazon.ca/dp/B06WV76V7C?th=1"
response = requests.get(url = link,)
soup = BeautifulSoup(response.content, 'html.parser') # Turns into a flag objects, can use soup methods
print(soup)
body_p = re.findall(">(.+)<",str(soup.find(id="productTitle")))[0].strip()
print("Title",body_p)

categories = str(soup.find_all("ul", {"class" : "a-unordered-list a-horizontal a-size-small"}))
categories = re.findall("\s+(.+)\s+</a>", categories)
for i in range(len(categories)): categories[i] = re.sub("&amp; ", "", categories[i])
print(categories)

# discount = re.finall(">(.+)<",)
cents=re.findall("<span class=\"a-price-fraction\">(.+?)</span>", str(soup.find_all("span", {"class":"a-price-fraction"})))
price = re.findall("<span class.+?>(.+?)<span class",str(soup.find_all("span", {"class": "a-price-whole"})))
print("Price",int(price[0])+(int(cents[0])*0.01))
# print(str(soup.find_all("span", {"class": "a-price-whole"})))

# Info in short
info_ans = re.findall("<.+?>(.+?)<.+?",str(soup.find_all("span",{"class":"a-size-base po-break-word"})))
info = re.findall("<span class=\"a-size-base a-text-bold\">(.+?)</span>",str(soup.find_all("td",{"class":"a-span3"})))
# print(info,"\n",info_ans,sep="")

desc = re.findall("<span class=\"a-list-item\">\s*(.+?)\s*<\/span>",str(soup.find_all("ul",{"class": "a-unordered-list a-vertical a-spacing-mini"})))
abt_this_item = ""
for i in range(len(desc)): abt_this_item += desc[i] + "\n"
abt_this_item = abt_this_item[:-1]
# print(abt_this_item)

productDescription = re.findall("<span>\s*(.+?)\s*<\/span>",str(soup.find_all("div",{"id": "productDescription"})))[0]
print(productDescription)

spec = [i.strip() for i in re.findall("<th class=\"a-color-secondary a-size-base prodDetSectionEntry\">\s*(.+)\s*</th>",str(soup.find_all("table",{"id": "productDetails_techSpec_section_1"})))]
specs = [i.strip() for i in re.findall("<td class=\"a-size-base prodDetAttrValue\">\s*\u200e(.+)\s*</td>",str(soup.find_all("table",{"id": "productDetails_techSpec_section_1"})))]
# All specs of the item
all_specs = {(spec[i],specs[i]) for i in range(len(spec))}
for i in range(len(info)):
    if info[i] not in all_specs:
        all_specs.add((info[i],info_ans[i]))
print("specs", all_specs)

more = str(soup.find_all("table",{"id":"productDetails_detailBullets_sections1","class":"a-keyvalue prodDetTable","role":"presentation"}))
ASIN = re.findall("<th class=\"a-color-secondary a-size-base prodDetSectionEntry\"> ASIN </th>.+?>\s*(.+?)\s*</td>",more)
rating = re.findall(" (.+?) out of 5 stars ",more)
date_first_available = re.findall("<th class=\"a-color-secondary a-size-base prodDetSectionEntry\"> Date First Available </th>.+?>\s*(.+?)\s*</td>",more)
manufacturer = re.findall("<th class=\"a-color-secondary a-size-base prodDetSectionEntry\"> Manufacturer </th>.+?>\s*(.+?)\s*</td>",more)
print("asin", ASIN)
print("Rating",rating)
print("date_first_available",date_first_available)
print("manufacturer", manufacturer)
