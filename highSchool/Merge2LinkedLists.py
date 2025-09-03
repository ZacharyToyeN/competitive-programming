class Solution:
    def mergeTwoLists(self, list1, list2):
        while list2.next != None:
            if list2.val >= list1.val:
                temp_node = list2
                list2.next = list1.next
                list1.next = list2
                list2 = list2.next
        return list1



"""
https://leetcode.com/problems/merge-two-sorted-lists/
class Solution:
    def mergeTwoLists(self, list1: Optional[ListNode], list2: Optional[ListNode]) -> Optional[ListNode]:
        while list2.next != None:
            if list2.val >= list1.val:
                temp_node = list2
                list2.next = list1.next
                list1.next = list2
                list2 = list2.next
        return list1"""