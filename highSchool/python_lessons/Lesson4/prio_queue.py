class PrioQueue():
    def __init__(self):
        self.elements = []

    def add_item(self, item, priority):
        self.elements.append((item, priority))

    def remove_highest_priority(self):

        if len(self.elements) == 0:
            return None
        min_num = self.elements[0][1]
        min_index = 0

        for index, item in enumerate(self.elements):
            if item[1] < min_num:
                min_num = item[1]
                min_index = index

        output = self.elements.pop(min_index)
        return output



if __name__ == "__main__":

    our_queue = PrioQueue()
    our_queue.add_item("headache", 10)
    our_queue.add_item("guy_with_torn_arm", 1)
    our_queue.add_item("broken_nail",15)


    next_patient = our_queue.remove_highest_priority()
    print(next_patient)
