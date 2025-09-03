// https://dmoj.ca/problem/ccc11j5

// can't be a loop because N nodes and N - 1 edges
// lca ?
// brute force? for the 2^5 (never includes the Nth person)
// there probably a better way

#include <bits/stdc++.h>
using namespace std;
const int INF = 0x3f3f3f3f;
const int MN = 10;
// should be a int[] not vector
vector<int> parent[MN]; // Tree
vector<int> child[MN];

int N;
int inc[MN];
bool vis[MN];

int force(int inc[MN], int cnt) {
    if(cnt == N) {


        int fail = 1; // 0 is fail, 1 is not fail
        // check if one of the nodes parents
        for(int i = 1; i < N; i++) {
            if(!inc[i] || vis[i]) continue; // its not included

            queue<int> qu;
            qu.push(i);
            while(!qu.empty()) {
                // cout << "Here " << place << endl;
                for(int next: child[qu.front()]) {
                    if(next == N) fail = 0;
                    if(!inc[next]) fail = 0;
                    qu.push(next);
                }
                qu.pop();
                if(!fail) break;

            }
        }
        // if(fail == 1) {
        //     cout << "Valid ";
        //     for(int i = 1; i <= N; i++) {
        //         // if(inc[i]) cout << i << " ";
        //         cout << inc[i] << " ";

        //     }
        //     cout << endl;
        // }
        return fail;
    }
    inc[cnt] = 1;
    int a = force(inc, cnt + 1);
    inc[cnt] = 0;
    int b = force(inc, cnt + 1);
    return a + b;

}


int main() {
    cin >> N;
    for(int i = 1; i < N; i++) {
        int a;
        cin >> a;
        parent[i].push_back(a);
        child[a].push_back(i);
    }
    int head = N, exclude = 0;
    while(parent[head].size() != 0) {
        head = parent[head][0];
        // cout << "head " << head << endl;
        exclude++;
    }
    exclude = max(1, exclude);

    // cout <<"Exlcuding " <<  exclude << endl;
    // for(int i = 0; i <= N; i++) {
    //     for(int j = 0; j < parent[i].size(); j++) {
    //         cout << "parent [" << i << "][" << j << "]: " << parent[i][j] << endl;
    //     }
    // }
    vector<int> ppl = {};
    for(int i = 1; i <= N; i++) {
        ppl.push_back(i);
    }
    cout << force(inc, 1) << endl;

    // cout << "HEAD " << head << endl;
    return 0;
}

/*
6
6
1
2
3
4




1
12
123
1 3
1234
1 34
12 4
1  4
12345
1 345
12 45
123 5
1  45
1 3 5
12  5
1   5
123456

for int i = 0; i < nodes.size(); i++ {
    for(int i 0)
}


*/