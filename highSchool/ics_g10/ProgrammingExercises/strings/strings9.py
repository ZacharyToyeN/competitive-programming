while True:
    phone = input("Phone: ")
    if phone == '000-000-0000':
        print("End of program")
        break
    else:
        print(phone[4::])