# http://www.pythonchallenge.com/pc/def/equality.html
# Goal: to use regex to find characters
import re
with open('/workspaces/104638755/args/pythonchallenge.com/level3.txt') as f:
    lines = [line.rstrip() for line in f]
pattern = '[^A-Z][A-Z]{3}([a-z])[A-Z]{3}[^A-Z]' # Exactly 3 uppercase around 1 lowercase
pattern_full = '[A-Z]{3}[a-z][A-Z]{3}' # prints the full pattern instead of just the lower case one
results = {}
results1 = []
for line in lines:
    found = re.findall(pattern, line)
    for result in found:
        if result in results:
            results[result] += 1
        else:
            results[result] = 1
        results1.append(result)
print(results)
print(results1)
# linkedlist