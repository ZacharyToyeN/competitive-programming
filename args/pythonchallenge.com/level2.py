# http://www.pythonchallenge.com/pc/def/ocr.html

# Find rare characters in super long text
text = open("/workspaces/104638755/args/pythonchallenge.com/level2.txt", "r")
freq = {}
for line in text:
    for char in line:
        if char in freq:
            freq[char] += 1
        else:
            freq[char] = 1
rare = 50
out = ''
for i in freq:
    if freq[i] < rare:
        out += i
print(out)
text.close()