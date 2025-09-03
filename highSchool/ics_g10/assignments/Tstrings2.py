name = input("Enter name: ").strip()
lastName = name[name.find(" ") + 1: ]
"""
phone = input("Enter a phone: ")
areaCode = phone[0:3:]
print(areaCode.find("416-"))

phone = input("Enter a phone number: ")
areaCode = phone[0:3:]
exchange = phone[3:6:]
identifier = phone[6:]
print(areaCode + "-" + exchange + "-" + identifier)
#416-393-1420


# Or you could
phone = input("Enter a phone number: ")
placement = phone.replace("-", "")
print(placement)


"""
