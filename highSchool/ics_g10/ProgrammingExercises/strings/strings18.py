text = input("Text ").replace(" ","").upper()
if text == text[::-1]:
    print("palindrome")
else:
    print("Not a palindrome")