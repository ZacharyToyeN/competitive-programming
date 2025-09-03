// https://dmoj.ca/problem/dmpg15s5

// tried with java but no pairs
// linesweep + lazy segtree? while only caring about parity
// anddd I'm not sure how to query
// sweep over x
// ----->
// 1 2 3
// 4 5 6
// 7 8 9


// Wait what about a 2d version of 2spooky4me
// run the line sweep on x = i
// then

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e4 + 4;
const int MT = 1 << 14;

int sweep[MN];

struct queued {
    int x;
    int y1;
    int y2;
};

struct customComp{
    bool operator()(queued const q1, queued const q2) {
        return q1.x > q2.x;
    }
};


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, M, tot = 0;
    cin >> N >> M;
    priority_queue<struct queued, vector<queued>, customComp> pq;

    for(int i = 0; i < M; i++) {
        int x, y, x2, y2;
        cin >> x >> y >> x2 >> y2;
        y2+=y;
        x2+=x;
        queued temp = {x, y, y2};
        pq.push(temp);
        temp = {x2, y, y2};
        pq.push(temp);
    }
    int curVal = 0, lastNum = 0;
    while(!pq.empty()) {
        auto [x, y, y2] = pq.top();
        pq.pop();
        // for every x val run a line sweep on x = pq.top().x
        sweep[y] ++;
        sweep[y2] ++;
        sweep[y] %= 2;
        sweep[y2] %= 2;


        if(x == pq.top().x) continue;
        // > 1 =
        int parity = 0, multipler = pq.top().x - x;
        // cout << x << ": ";
        for(int i = 0; i < N+2; i++) {
            // cout << sweep[i] << " ";
            parity += sweep[i] % 2;
            // cout << "Parity is " << parity << endl;
            if(parity % 2 == 1) tot += multipler;
        }
        // cout << endl << "tot: "<<tot <<endl;
    }
    cout << tot << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
10 2
0 0 10 10
2 2 8 8
*/















// #include <bits/stdc++.h>
// #define ll long long
// // #define int long long
// #define endl "\n"
// #define pb(x) push_back(x)
// #define mp(x, y) make_pair(x, y)
// using namespace std;
// const int INF = 0x3f3f3f3f;
// const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 1e4 + 4;
// const int MT = 1 << 14;

// int segtree[MT*2], lazy[MT*2], count[MT*2];

// struct queued {
//     int x;
//     int y1;
//     int y2;
// };

// struct customComp{
//     bool operator()(queued const q1, queued const q2) {
//         return q1.x > q2.x;
//     }
// };


// void pushdown (int idx, int segl, int segr) {
//     int mid = (segl + segr) / 2;
//     segtree[idx*2] += lazy[idx];
//     segtree[idx*2+1] += lazy[idx];
//     lazy[idx*2] = lazy[idx];
//     lazy[idx*2+1] = lazy[idx];
//     lazy[idx] = 0;
// }

// int update (int l, int r, int idx, int segl, int segr) {
//     // cout << "Updating " << idx << endl;
//     if(l >= segr || r <= segl) return 0;
//     if(l <= segl && r >= segr) {
//         lazy[idx]++; // flip
//         lazy[idx] %= 2;
//         segtree[idx]++;
//         segtree[idx]%=2;
//         return segtree[idx];
//     }
//     pushdown(idx, segl, segr);
//     segtree[idx] = update(l, r, idx*2, segl, (segl + segr)/2) + update(l, r, idx*2+1, (segl + segr)/2, segr);
//     segtree[idx] %= 2;
//     return segtree[idx];
// }


// void fulldown(int l, int r, int idx, int segl, int segr) {
//     // cout << "downing " << idx << endl;
//     // if(l >= segr || r <= segl) return;
//     if(segr-segl <= 1) {
//         return;
//     }
//     pushdown(idx, segl, segr);
//     int mid = (segl+segr)/2;
//     fulldown(l, r, idx*2, segl, mid); fulldown(l, r, idx*2+1, mid, segr);
// }

// int main() {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int N, M, tot = 0;
//     cin >> N >> M;
//     priority_queue<struct queued, vector<queued>, customComp> pq;

//     for(int i = 0; i < M; i++) {
//         int x, y, x2, y2;
//         cin >> x >> y >> x2 >> y2;
//         queued temp = {x, y, y2};
//         pq.push(temp);
//         temp = {x2, y, y2};
//         pq.push(temp);
//     }

//     while(!pq.empty()) {
//         auto [x, y, y2] = pq.top();
//         pq.pop();
//         update(y, y2, 1, 0, MT);
//         cout << "y " << y << " y2 " << y2 << " x " << x << endl;
//         // if(x == pq.top().x) continue;

//         // query here
//         // int linetot = 0;
//         fulldown(0, MT, 1, 0, MT);

//         for(int i = 0; i < MT*2; i++) if(segtree[i] != 0) cout << "segtree[" << i << "] " << segtree[i] << endl;
//         for(int i = 0; i < MT*2; i++) if(lazy[i] != 0) cout << "lazy[" << i << "] " << lazy[i] << endl;

//         for(int i = MT; i < N+MT; i++) {
//             if(segtree[i] % 2 == 1) tot++;
//         }


//     }
//     cout << tot << endl;



//     return 0;
// }
// // You need to just AC more (this is now free motivation)