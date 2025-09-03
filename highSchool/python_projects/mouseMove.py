from Xlib import X, display
d = display.Display()
s = d.screen()
root = s.root
root.warp_pointer(300,300)
d.sync()

# import mouse
# mouse.move("500", "500")
# mouse.click() # default to left click
# mouse.right_click() # Right click
# mouse.double_click(button='left') # Double click left
# mouse.double_click(button='right') # double click right
# mouse.press(button='left') # Press
# mouse.release(button='left') # Realse