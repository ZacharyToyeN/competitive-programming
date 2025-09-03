def check(input):

    x = 0
    sum = 0
    string = ''
    valid = ''


    for i in range (0, len(input) + 1): 
        if i % 2 == 0 :
            string += input[-i : -i - 1 : -1 ]
        else:
            sum += int(input[-i : -i - 1 : -1])


    for j in range (len(string)) :
        temp_string = string[j]
        temp_string = str(int(temp_string) * 2)
        if len(temp_string) > 1 :
            sum += int(temp_string[0]) + int(temp_string[1])
        else :
            sum += int(temp_string)

    if sum % 10 == 0 :
        valid = 'VALID'
    else :
        valid = 'INVALID'
    return valid




    def check_digit(card_num):

        total = 0
        check_digit = ''
        to_be_added = ''
        card_num = str(card_num)

        for i in range (1, len(card_num) + 1) :
            if i % 2 != 0 :
                to_be_added +=str(int(card_num[-i : -i - 1 : -1])*2)
            else:
                to_be_added += card_num[-i : -i - 1 : -1 ]

        for i in range(len(to_be_added)):
            total += int(to_be_added[i])

        if total % 10 == 0 :
            check_digit = '0'
        else :
            check_digit = 10 - total % 10
        return(check_digit)

go = True

while go:
    function = input('Hello would you like to:\n\n(c)heck a VISA or Mastercard credit card number\n(g)enerate a check digit for a VISA or Mastercard credit card number\n(q)uit the program\n')

    if function == 'c':
        check = input('Enter your VISA or Mastercard number for validation: ' )
        validity = check(check)
        print('The VISA/Master card number {} is {}'.format(check, validity))
    elif function == 'g':
        gen = int(input)
        (check_digit(gen))
    elif function == 'q':
        print("Have a good day!")
        go = False
    else :
        print('Please enter a valid input (c, g, q')