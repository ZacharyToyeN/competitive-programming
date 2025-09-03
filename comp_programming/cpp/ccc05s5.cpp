// https://dmoj.ca/problem/ccc05s5
// I have never successfully implemented a Red-Black tree so lets see how splay goes
// This took me way longer than it should have

// I bet this code could physically hurt people just by glancing at it

#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e5 + 4;
const int MOD = 1e9 + 7;

struct Node {
    int val;
    int stSize; // subtree size
    Node* parent; // The node's parent
    Node* left; // The node's left child
    Node* right; // The node's right child
};

void bashHeadAgainstWall(int val, Node* root) {
    if(val > 10) return;
    if(root->val) cout << "depth: " << val << " " << root->val << " stSize: " << root->stSize << endl;
    if(root->left) bashHeadAgainstWall(val+1, root->left);
    if(root->right) bashHeadAgainstWall(val+1, root->right);
}


// ok so rotation on the node brings it up

// node2
// /  \
//a   node
//   /   \
//  b     c


void rotR(Node* node) {
    Node* node2 = node->parent;
    Node* b = node->left;
    // cout << "Splay left " << node->val <<  " " << node2->val << endl;
    // if(b) cout << "b " << b->val << endl;
    // else cout << b << endl;

    node2->stSize -= node->stSize;

    if(node2->parent) {
        if(node2->parent->left == node2) node2->parent->left = node;
        else node2->parent->right = node;
    }
    node->parent = node2->parent;

    node->left = node2;
    node2->parent = node;

    node2->right = b;
    if(b) {
        b->parent = node2;
        node2->stSize += b->stSize;
    }

    node->stSize = 1;
    if(node->right) node->stSize += node->right->stSize;
    if(node->left) node->stSize += node->left->stSize;
}

void rotL(Node* node) {
    Node* node2 = node->parent;
    Node* b = node->right;

    node2->stSize -= node->stSize;

    // cout << "Splay right " << node->val << endl;
    // cout << "par " << node->parent->val << endl;
    // cout << "B " << b << endl;

    if(node2->parent) {
        if(node2->parent->left == node2) node2->parent->left = node;
        else node2->parent->right = node;
    }
    node->parent = node2->parent;

    node->right = node2;
    node2->parent = node;

    // cout << node2->left << endl;

    node2->left = b;
    if(b) {
        b->parent = node2;
        node2->stSize += b->stSize;
    }

    node->stSize = 1;
    if(node->right) node->stSize += node->right->stSize;
    if(node->left) node->stSize += node->left->stSize;
}

// Everytime I water my tree it changes wierdly

// ok so double right rotations is rotR(node) twice
// but right left is rotR(node) then rotL(node) ??

// wait just rotate on the same side? if the node is left side, then do left rot
Node* splay(Node* node) {
    // cout << "Starting a splay on " << node->val << endl;
    // cout << node->parent->val << endl;
    int breaker = 0;
    while(node->parent) {
        // cout << "Node: " << node->val  << " " << node->left << " " << node->right << " "  << node->parent << endl;
        // if(node->left) cout << "left val " << node->left->val << endl;
        // if(node->right) cout << "right val " << node->right->val << endl;
        // if(node->parent) {
        //     cout << "parent val " << node->parent->val << endl;
        //     if(node->parent->left) cout << "parent left val " << node->parent->left->val << endl;
        //     if(node->parent->right) cout << "parent right val " << node->parent->right->val << endl;
        // }

        // if(node->parent->parent) {
        //     if(node->parent->left == node) {
        //         rotL(node);
        //     }
        //     if(node->parent->right == node) {
        //         rotR(node);
        //     }
        // }
        if(node->parent->left == node) {
            // cout << "L" << endl;
            rotL(node);
        }
        else if(node->parent->right == node) {
            // cout << "R" << endl;
            rotR(node);
        }
        // if(breaker == 2) break;
        // breaker++;
        // cout << "damn " << node-> val << endl;
        // cout << "d " << (node->parent->val) << endl;
    }
    // cout << "AFTER SPLAY" << endl;
    // cout << "Node: " << node->val  << " " << node->left << " " << node->right << " "  << node->parent << endl;
    //     if(node->left) cout << "left val " << node->left->val << endl;
    //     if(node->right) cout << "right val " << node->right->val << endl;
    //     if(node->parent) cout << "parent val " << node->parent->val << endl;
        // if(node->parent->left) cout << "parent left val " << node->parent->left->val << endl;
        // if(node->parent->right) cout << "parent right val " << node->parent->right->val << endl;
    // cout << "is null parent? " << (node->parent == NULL) << endl;
    // bashHeadAgainstWall(0, node);
    // cout << "end " << endl;
    return node;
}


int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    cout << fixed << setprecision(4);
    int N;
    cin >> N;

    int r;
    cin >> r;
    Node* root = new Node{r, 1, NULL, NULL, NULL};

    // Node* rootRef = &root;
    double tot = 1;
    for(int i = 1; i < N; i++) {
        // bashHeadAgainstWall(0, root);
        cin >> r;
        double counter = 0;
        Node* rootRef = root;
        while(rootRef) {
            rootRef->stSize++;
            // cout << "rootRef: " << rootRef->left << " " << rootRef->val << " " << rootRef->right << endl;
            if(r > rootRef->val) {
                if(rootRef->left) counter += rootRef->left->stSize; // it's bigger than [counter] other scores that have happened so far.
                counter++; // it's bigger than the node it's going right of

                if(rootRef->right) {
                    rootRef = rootRef->right;

                }
                else {
                    rootRef->right = new Node{r, 1, rootRef, NULL, NULL};
                    root = splay(rootRef->right);
                    break;
                }
            }
            else {
                if(rootRef->left) {
                    rootRef = rootRef->left;
                }
                else {
                    rootRef->left = new Node{r, 1, rootRef, NULL, NULL};
                    root = splay(rootRef->left);
                    break;
                }
            }
            // cout << "counter is " << counter << endl;
        }
        // cout << r<< " place " << i-counter+1 << endl;
        tot += i-counter+1;

    }
    // bashHeadAgainstWall(0, root);
    // cout << tot << endl;
    cout << tot / N << endl;

    return 0;
}
// You need to just AC more

/*
5
100
200
150
170
50

*/