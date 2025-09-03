price = float(input("Eneter price of dinner: "))
if price > 50:
    price = round(price*0.95,2)
    print("New price after discount is $", price)
print("The final price with tax is $", round(price * 1.13, 2))