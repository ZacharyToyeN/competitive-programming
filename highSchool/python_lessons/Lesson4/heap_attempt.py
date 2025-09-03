"""
Trying to implement a min heap
             1
      2               3
  4       5       6       7
8   9   10  11  12  13  14  15

11 parent = INDEX -> 11 // 2 -> INDEX 5
5 parent = INDEX -> 5 // 2 -> INDEX 2
2 parent = INDEX -> 2 // 2 -> INDEX 1

Wait lists start a index 0 . . .
10 parent = INDEX -> 9 // 2 -> INDEX 4
which is wrong

"""


class MinHeap():
    def __init__(self):
        self.heap = [] # Because its a "binary tree" and node.left = node * 2, node.right = node * 2 + 1

    def add_element(self, element): # Needs to be added to the left most thing
        self.heap.append(element)
        parent = len(self.heap) // 2 - 1 # Element.parent  ??? DO I NEED (len(self.heap) + 1 ) // 2 - 1 OR len(self.heap) // 2 - 1 ????
        pointer = len(self.heap) - 1    # Pointer
        while pointer != 1: # Child is the root so its done
            if self.heap[parent] <= self.heap[pointer]: # child >= parent so we are done
                break
                #print(self.heap, pointer, parent)
            # the fact that we didn't break out of the loop proves that
            # child < parent
            self.heap[parent], self.heap[pointer] = self.heap[pointer], self.heap[parent] # Swap if true
            parent, pointer = (parent + 1) // 2, parent # set new values of parent and child

        #print(self.heap)

    def remove_element(self): # Removes the top element
        # instead of this, I would just replace the last element in the list in the front

        self.heap[0] = float('inf') # Can't think of anyother way to do this
        parent = 0
        left = 1 # Element 1 (element 2 in the heap)
        right = 2 # element 2 (element 3 in the heap)
        while left < len(self.heap) and right < len(self.heap):
            if self.heap[left] <= self.heap[right]:
                self.heap[parent], self.heap[left] = self.heap[left],  self.heap[parent]
                parent = left
                left = (parent + 1) * 2 # parent + 1 because arrays start at 0
                right = (parent + 1) * 2 + 1 # parent + 1 because arrays start at 0
            elif self.heap[left] > self.heap[right]:
                self.heap[parent], self.heap[right] = self.heap[right],  self.heap[parent]
                parent = right
                left = (parent + 1) * 2 # parent + 1 because arrays start at 0
                right = (parent + 1) * 2 + 1 # parent + 1 because arrays start at 0
        self.heap.pop(parent)

    def printHeap(self):
        return self.heap



Heap = MinHeap()
for i in [1,345,37,435,23,4,75,5]:
    Heap.add_element(i)
print(Heap.printHeap())

for i in range(3):
    Heap.remove_element()
    print(Heap.printHeap())
