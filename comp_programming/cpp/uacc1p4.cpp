// https://dmoj.ca/problem/uacc1p3

// Graph theory + simpe math
// cant use bfs ? idk need some kind of back tracking

// 1 based indexing
// double for precision

// maybe too slow at N^2logN
// WHY ARE ALL MY VALUES OFF??!?!?!??!?!?!??!?!?!?!?!?!?!?!?!? HELPPPPPPPPPPP


// I hate flow now
// IM STUPIDDDDD
#include <bits/stdc++.h>

using namespace std;
// #define int long long
const int MN = 1e6 + 5;


vector<pair<int, double>> children[MN];
vector<int> parents[MN];
double pollu[MN], water[MN];
vector<pair<double, double>> curPol[MN];
bool finished[MN];
bool head = true;

// this functions will win
int win(int n) {
    deque<int> qu; // need to push front
    qu.push_front(n);

    while(!qu.empty()) {
        int x = qu.front();
        if(finished[x]) {
            qu.pop_front();
            continue;
        }
        // cout << "At " << x << endl;
        bool fail = false;
        for(int i = 0; i < parents[x].size(); i++) { // bad because its * O(N) but how to not brute force it ???
            if(!finished[parents[x][i]]) {
                fail = true;
                qu.push_front(parents[x][i]); // needs to compute this first
            }
        }
        if(fail) continue;
        if(head) {
            head = false;
            water[x] = 100;
        }

        qu.pop_front(); // ready to compute
        // cout << "cur pollution " << pollu[x] << endl;

        double tot = 0;
        for(auto [amt, percent]: curPol[x])tot += percent;
        for(auto [amt, percent]: curPol[x]) {
            // cout << "test " << x << ": " << amt << " * " << percent << " / " << tot << " = " << amt * percent/tot  << endl;
            pollu[x] += amt * percent/tot;
        }

        for(auto [next, percent]: children[x]) {
            // cout << next << ": "  << (double)pollu[x]  << " " << percent << endl;
            curPol[next].push_back({(double)pollu[x], percent * water[x]});
            // cout << "water inc " << next << ": " << percent  << " * " << water[x] << " = " << percent * water[x] << endl;
            water[next] += percent * water[x];
        }
        finished[x] = true;

    }
    while(!qu.empty()) {
        cout << qu.front() << endl;
        qu.pop_front();
    }

    return 0;
}


int32_t main() {
    int N, M; // N - nodes; M - connections
    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int u, v, p;
        cin >> u >> v >> p;
        children[u].push_back({v, p/100.0});
        parents[v].push_back(u);
    }
    for(int i = 1; i <= N; i++) cin >> pollu[i];

    for(int i = 1; i <= N; i++) {
        if(!finished[i]) win(i);
    }


    for(int i = 1; i <= N; i++) {
        cout << setprecision(20) << pollu[i] << endl;
    }

    return 0;
}


/*
2 8
1 2 19
1 2 6
1 2 2
1 2 3
1 2 17
1 2 20
1 2 32
1 2 1
100 2

100 102

*/