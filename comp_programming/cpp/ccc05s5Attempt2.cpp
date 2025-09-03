// https://dmoj.ca/problem/ccc05s5

// probably an edge case is wrong?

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
    int stSize; // subtree size (including the node itself)
    Node* parent; // The node's parent
    Node* left; // The node's left child
    Node* right; // The node's right child
};

// ok so rotation on the node brings it up
void rotR(Node* node) {
    Node* node2 = node->parent;
    Node* b = node->left;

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

    if(node2->parent) {
        if(node2->parent->left == node2) node2->parent->left = node;
        else node2->parent->right = node;
    }
    node->parent = node2->parent;

    node->right = node2;
    node2->parent = node;

    node2->left = b;
    if(b) {
        b->parent = node2;
        node2->stSize += b->stSize;
    }

    node->stSize = 1;
    if(node->right) node->stSize += node->right->stSize;
    if(node->left) node->stSize += node->left->stSize;
}


// wait just rotate on the same side? if the node is left side, then do left rot
Node* splay(Node* node) {
    while(node->parent) {
        if(node->parent->left == node) rotL(node);
        else if(node->parent->right == node) rotR(node);
    }
    return node;
}


int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, r;
    cin >> N >> r;

    Node* root = new Node{r, 1, NULL, NULL, NULL};
    double tot = 1;

    for(int i = 1; i < N; i++) {
        cin >> r;
        double counter = 0; // number of scores the new store is smaller than
        while(root) {
            root->stSize++;
            if(r > root->val) { // only greater than the value will go right
                if(root->right) root = root->right;
                else {
                    root->right = new Node{r, 1, root, NULL, NULL};
                    root = splay(root->right);
                    break;
                }
            }
            else {
                if(root->right) counter += root->right->stSize;
                counter++;

                if(root->left) root = root->left;
                else {
                    root->left = new Node{r, 1, root, NULL, NULL};
                    root = splay(root->left);
                    break;
                }
            }
        }
        tot += counter + 1;
    }
    cout << fixed << setprecision(2) << round(tot / N * 100) / 100 << endl;

    return 0;
}
// You need to just AC more
