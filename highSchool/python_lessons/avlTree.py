import sys

class Node():
    def __init__(self, value, left = None, right = None, height = 0):
        self.left = left
        self.right = right
        self.value = value
        self.height = height

class AVLTree():
    def __init__(self, root):
        self.root = Node(root)

    def balance(self,node):
        if not node:
            return 0
        if not node.left:
            left = 0
        else:
            left = node.left.height
        if not node.right:
            right = 0
        else:
            right = node.right.height

        return left - right
    def height_val(self, node):
        if not node:
            return 0
        if not node.left:
            left = 0
        else:
            left = node.left.height
        if not node.right:
            right = 0
        else:
            right = node.right.height

        return 1 + max(left, right)

    def setheight(self):
        self.setHeight(self.root)
    # Attempt to set the height of every node in the tree
    def setHeight(self,place): # HMMMMMMMM idk
        if not place.right or not place.left:
            place.height = self.height_val(place)
            return place.height
        place.left.height = self.setHeight(place.left)
        place.right.height = self.setHeight(place.right)


        pass

    # Wrapper function
    def insertVal(self,value):
        current_node = self.insert(value,self.root)
        self.insertBalance(value, current_node)
    # Insert a value with auto balancing

    def insert(self, value, current_node = None):
        if not current_node:
            current_node = self.root
        if value > current_node.value:
            if current_node.right:
                self.insert(value, current_node.right)
            else:
                self.height_val(current_node)
                current_node.right = Node(value)

        elif value < current_node.value:
            if current_node.left:
                self.insert(value,current_node.left)
            else:
                current_node.left = Node(value)
                current_node.height = self.height_val(current_node)
        # If value is in the tree then return
        return current_node

    def insertBalance(self, value, current_node):

        balance = self.balance(current_node) # Gets the balance factor
        print(balance)
        # If value is in the tree then return
        if balance > 1: # Unbalanced to the right
            if key < current_node.left.value:
                self.RRotate(current_node) # Right rotation
            else:
                root.left = self.LRotate(root.left) # Left Right Rotation
                self.RRotate(current_node)

        if balance < -1: # Unbalanced to the left
            if key > current_node.right.value:
                self.LRotate(current_node) # Left rotation
            else:
                current_node.right = self.RRotate(root.right) # Right Left Rotation
                self.LRotate(current_node)


    def LRotate(self, rotate_node): # rotate_node is the node you want to Rotate
        right_node = rotate_node.right # Take the node to bring up, becomes rotate node's parent (rotate_node is the left child)
        child_node = right_node.left # The right node's child, that becomes rotate node's right child
        # Assignment
        right_node.left = rotate_node
        rotate_node.right = child_node
        # Update height factor
        right_node.height = right_node.right
        """
        let rotate_node = 1, right_node = 3, child_node = 2
        Start:       1
                    / \
                   2   3

        End:        3
                    /
                    1
                    \
                    2
        """
        return right_node
    def RRotate(self, rotate_node):
        right_node = rotate_node.left # Take the node to bring up, becomes rotate node's parent (rotate_node is the left child)
        child_node = right_node.right # The right node's child, that becomes rotate node's right child
        # Assignment
        right_node.right = rotate_node
        rotate_node.left = child_node
        pass




    # Print the tree, not my code
    def printHelper(self, currPtr, indent, last):
        if currPtr != None:
            sys.stdout.write(indent)
            if last:
                sys.stdout.write("R----")
                indent += "     "
            else:
                sys.stdout.write("L----")
                indent += "|    "
            print(currPtr.value)
            self.printHelper(currPtr.left, indent, False)
            self.printHelper(currPtr.right, indent, True)


avl = AVLTree(5)
avl.insertVal(4)
avl.insertVal(1)
avl.insertVal(32452)
avl.insertVal(6)
avl.printHelper(avl.root, "", True)