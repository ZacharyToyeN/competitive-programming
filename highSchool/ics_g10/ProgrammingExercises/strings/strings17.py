text = input("Text ").replace(" ","")
if text == text[::-1]:
    print("palindrome")
else:
    print("Not a palindrome")