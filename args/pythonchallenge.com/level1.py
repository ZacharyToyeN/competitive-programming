# http://www.pythonchallenge.com/pc/def/map.html
message = "g fmnc wms bgblr rpylqjyrc gr zw fylb. rfyrq ufyr amknsrcpq ypc dmp. bmgle gr gl zw fylb gq glcddgagclr ylb rfyr'q ufw rfgq rcvr gq qm jmle. sqgle qrpgle.kyicrpylq() gq pcamkkclbcb. lmu ynnjw ml rfc spj.".lower()
# This ceaser cipher shifts by 2 the long text at the bottom
def ceaserS2(message):
    output = ''
    for i in message:
        if ord('a') <= ord(i) and ord(i) <= ord('z'):
            shifted = ord(i) + 2
            if shifted >= ord('z'):
                shifted -= 26
            output += chr(shifted)
        else:
            output += i
    return output
print(ceaserS2(message))

normal = "abcdefghijklmnopqrstuvwxyz"
shift2 = "yzabcdefghijklmnopqrstuvwx"
# This uses maketrans() by 2 on the url
url = "http://www.pythonchallenge.com/pc/def/map.html"
url = "map"
# print(url.maketrans(normal, shift2))
# Screw that it's useless

print(ceaserS2(url))

