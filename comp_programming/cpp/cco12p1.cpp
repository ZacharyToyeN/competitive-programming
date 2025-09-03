// https://dmoj.ca/problem/cco12p1
// --Previously failed-- gotta not repeat stuff if the same number is reachable in the same # of ops
// Yay exams are over, time to grind problems

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 5e6;

bool reachable[7][MN]; // # ops, num reached
bool keys[11];

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int W, D, V;
    cin >> W >> D;
    for (int number = 0; number < D; number++) {
        int temp;
        cin >> temp;
        keys[temp] = true;
    }
    // brute force using a queue
    priority_queue<pair<int, int>> pq;
    for (int i = 0; i < 10; i++) { // push all starting keys
        if(keys[i]) pq.push(make_pair(0, i));
    }
    while (!pq.empty()) {
        int nextNum = pq.top().second;
        int operationNum = pq.top().first;
        pq.pop();
        for (int number = 0; number < 10; number++) {
            if (!keys[number]) continue;
            int addition = nextNum + number, mult = nextNum * number;
            if (operationNum + 1 != W) { // Do all possible computations
                if (addition <= 5000000) {
                    if(!reachable[operationNum + 1][addition]) {
                        pq.push(make_pair(operationNum + 1, addition));
                        reachable[operationNum + 1][addition] = true;
                    }
                }
                if (mult <= 5000000) {
                    if(!reachable[operationNum + 1][mult]) {
                        pq.push(make_pair(operationNum + 1, mult));
                        reachable[operationNum + 1][mult] = true;
                    }
                }
            }
            else { // reachable numbers
                reachable[W][addition] = true;
                reachable[W][mult] = true;
            }
        }
    }
    cin >> V;
    for (int i = 0; i < V; i++) {
        int temp;
        cin >> temp;
        if (reachable[W][temp]) cout << "Y" << endl;
        else cout << "N" << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
6
3
6
7
8
1
35336
*/