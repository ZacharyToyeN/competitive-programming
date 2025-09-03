

class Node():
    def __init__(self, value, left = None, right = None):
        self.left = left
        self.right = right
        self.value = value

class Tree():
    def __init__(self, root):
        self.root = root

    def insert(self, value, current_node = None):
        if not current_node:
            current_node = self.root
        if value > current_node.value:
            if current_node.right:
                self.insert(value, current_node.right)
            else:
                current_node.right = Node(value)

        elif value < current_node.value:
            if current_node.left:
                self.insert(value,current_node.left)
            else:
                current_node.left = Node(value)
        # If value is in the tree then return
        return


    def find(self, value, current_node = None, return_list = ['root']):
        if not current_node:
            current_node = self.root
        if value == current_node.value:
            return return_list

        if value > current_node.value:
            if current_node.right:
                return_list.append('right')
                return self.find(value,current_node.right,return_list)
            else:
                return "Value not in Binary Tree"

        elif value < current_node.value:
            if current_node.left:
                return_list.append('left')
                return self.find(value,current_node.left,return_list)
            else:
                return "Value not in Binary Tree"

def printTree(root):
  print(root.value)
  if root.left:
    printTree(root.left)
  if root.right:
    printTree(root.right)

def printTree2(root):
  curr = [root]
  next = []

  while len(curr):
    for item in curr:
      print(item.value,end = ' ')
      if item.left:
        next.append(item.left)
        print("some")
      if item.right:
        next.append(item.right)
        print("Garbage")
    curr = next
    next.clear()
    print()


# Builds balanced tree using sorted list
def build_tree(sorted_list, current_node):
    mid = len(sorted_list) // 2
    current_node.value = sorted_list[mid]
    left = sorted_list[:mid]
    right = sorted_list[mid+1:]
    print(f"MID: {current_node.value}\nLeft: {left}\nRight: {right}\n")

    if len(right) == 1:
        print("Len right = 1")
        current_node.right = Node(right[0])
    if len(left) == 1:
        print("Len left = 1")
        current_node.left = Node(left[0])

    if len(right):
        current_node.right = Node(0)
        build_tree(right, current_node.right)

    if len(left):
        current_node.left = Node(0)
        build_tree(left, current_node.left)

# Driver func
# Sorted list is a soorted list
def start_build_tree(sorted_list):
    blankNode = Node(0)
    build_tree(sorted_list, blankNode)
    return Tree(blankNode)


root = Node(5)
binary_tree = Tree(root)

binary_tree.insert(6)
binary_tree.insert(7)
binary_tree.insert(1)
binary_tree.insert(4)
print(binary_tree.find(7))
# print(binary_tree.root.value)
# print(binary_tree.root.right.value)
# print(binary_tree.root.right.right.value)
# print(binary_tree.root.left.value)
# print(binary_tree.root.left.right.value)
print('\n\n\n')
printTree(binary_tree.root)
print('\n')
TREE = start_build_tree([1,2,3,4,5,6,7])
print(TREE.root.right.value)
print()
printTree(TREE.root)
