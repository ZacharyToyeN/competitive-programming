// https://dmoj.ca/problem/waterloo2023wc
// You need to just AC more (this is now free motivation)

// It's not graph theory hmmmm also it seems like all nodes have edges to all other nodes
// One limit is the total number of chips can't be greater than (N-1)^2 - 1 at N(N-2) chips every node is full.
// Ok there are cycles so I need to check for that. but while loop may be still too slow

// needs ll ? because 25*10e10?

// otherwise run a while loop? Probably too slow
// Removed the break ?
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MN = 5e5 + 4;
// Using diff and added is much better than incrementing every node every time.
int original[MN], nums[MN], diff[MN]; // barely fits

int32_t main() {
    int N, added = 0, total = 0;
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> nums[i];
        original[i] = nums[i];
        total += nums[i];
    }
    if(total > N * (N - 2)) {
        cout << "Recurrent" << endl;
        return 0;
    }

    bool win = false, looped = false; // don't know how to name things
    while(!win) {
        win = true; // if there are no changes then it's over

        for(int i = 0; i < N; i++) {
            if(nums[i] + diff[i] + added >= N-1) {
                nums[i] -= (N-1); // remove d from node i;
                diff[i]--; // cancel the extra added value to every node for i;
                added++; // add i to every node;
                win = false;
            }
        }

        // This should just increase the constant factor . . . . I hope
        // Check for loops
        looped = true;
        for(int i = 0; i < N; i++) {
            if(nums[i] + diff[i] + added != original[i]) {
                looped = false;
                break;
            }
        }
        if(looped) {
            cout << "Recurrent" << endl;
            return 0;
        }
    }
    for(int i = 0; i < N; i ++) {
        cout << nums[i] + diff[i] + added;
        if(i != N-1) cout << " ";
    }
    cout << endl;

    return 0;
}

/*

5
4 4 4 1 0


0 5 5 2 1
1 1 6 3 2
2 2 2 4 3
3 3 3 0 4
4 4 4 1 0
*/