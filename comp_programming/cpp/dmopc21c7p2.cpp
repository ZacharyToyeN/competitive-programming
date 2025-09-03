// // https://dmoj.ca/problem/dmopc21c7p2

// // and i did it in O(N*Q) :(

// // pointers?!
// // definetly didn't spend a couple weeks on this. . .
// // IM SO STUPID
// // ALL I SEE IS **
// // POINTER TO THE POINTER OT THE POINTEr OTO Tthe pointer
// // THE SANITY CHECKS AREN'T INSANE
// #include <iostream>
// #include <list>


// using namespace std;

// struct linked {
//     int val;
//     struct linked *parent;
//     struct linked *next;
// };

// struct linked* find(struct linked** head, int val) {
//     while(head != NULL) {
//         if((*head)->val == val) return *head;
//         head = &((*head)->next);
//     }

//     return NULL;
// }

// struct linked** win(struct linked** head_ref, int left, int right, int k) {
//     struct linked** head = head_ref;
//     struct linked* l = find(head_ref, left);
//     struct linked* r = find(head_ref, right);
//     struct linked* moveTo = NULL;
//     if(k != 0) moveTo = find(head_ref, k);

//     // join the scarf so that left and right can be removed
//     if(r->next != NULL) r->next->parent = l->parent;
//     if(l->parent != NULL) l->parent->next = r->next;
//     else { // left was the front
//         (*head) = (r->next);
//     }

//     if (k == 0) {
//         r->next = *head;
//         r->parent = NULL;
//         (*head)->parent = r;
//         (*head) = l; // WHYYYYYY
//         // why doesn't head = &l work?
//     }
//     else {
//         if(moveTo->next == NULL) {
//             moveTo->next = l;
//             l->parent = moveTo;
//         }
//         else {
//             moveTo->next->parent = r;
//             r->next = moveTo->next;
//             l->parent = moveTo;
//             moveTo->next = l;
//         }
//     }

//     return head;
// }



// int main () {
//     int N, Q;
//     cin >> N >> Q;
//     // init scarf
//     struct linked temp_head = {1, NULL, NULL};
//     struct linked *iter = &temp_head;
//     struct linked *pointing = &temp_head;
//     struct linked **head = &pointing;
//     for(int i = 2; i <= N; i++) {
//         struct linked *newl = new linked {i, iter, NULL};
//         iter->next = newl;
//         iter = newl;
//     }

//     struct linked *ptr = *head;


//     for(int i = 0; i < Q; i++) {
//         int l, r, k;
//         cin >> l >> r >> k;
//         struct linked *ptr = *head;
//         struct linked *left = NULL;
//         struct linked *right = NULL;
//         struct linked *moveTo = NULL;

//         head = win(head, l, r, k);
//     }
//     ptr = *head;
//     while(ptr != NULL) {
//         cout << ptr->val;
//         if(ptr->next != NULL) cout << " ";
//         ptr = ptr->next;
//     }
//     cout << endl;
// }
// /*
// 6 3
// 4 5 1
// 5 6 0
// 2 2 3
// */

// https://dmoj.ca/problem/dmopc21c7p2

// I give up
// It's over
// There's a built in data structure for this, I thought that I could make my own . . .
// wtf it does everything for me, no effort

// stuck in O(N*Q) time
// returning 0 probably doens't matter but still
#include <iostream>
#include <list>
#include <algorithm>

using namespace std;

int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    int N, Q;
    cin >> N >> Q;
    list<int> scarf = {};
    for(int i = 1; i <= N; i++) {
        scarf.push_back(i);
    }

    for(int i = 0; i < Q; i++) {
        int l, r, k;
        cin >> l >> r >> k;
        auto left = find(scarf.begin(), scarf.end(), l); // find the left num
        auto right = next(find(scarf.begin(), scarf.end(), r), 1); // find the right num
        auto moveTo = find(scarf.begin(), scarf.end(), k);
        if(k != 0) moveTo = next(moveTo, 1); // it inserts before the pointer
        // store the part to be moved
        list<int> hold(left, right); // template< class InputIt >list( InputIt first, InputIt last, const Allocator& alloc = Allocator() );
        scarf.erase(left, right); // delete the part
        if(k == 0) scarf.splice(scarf.begin(), hold); // add to head if 0
        else scarf.splice(moveTo, hold); // else move it
    }
    for(int num: scarf) cout << num << " "; // I swear if it doesn't format because of the extra space
    cout << endl;

    return 0;
}