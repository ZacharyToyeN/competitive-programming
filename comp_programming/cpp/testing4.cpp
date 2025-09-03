// https://dmoj.ca/problem/segments

// Line sweep the X axis with updates and stuff, so at point y there are n segments that can be touched by n segments
// Maybe it's not optimal to only look at the starts and ends of the segments . . . . that would not be good.

// line sweep and for every line sweep, copy the line sweep array and the line sweep and then line sweep from there while keeping touched segments in a segtree
// time complexity should be (N^2logN^3) ?

// memory issues? well doesn't really matter because of getting WAs
// testing not using long long because numbers aren't that big

// x value, segment number, 1 = add -1 = subtract
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 1e5 + 5; // needs 1e5
const int MN = 1 << 17; // segtree moment

// int segmentPoints[MN][2];
int lupdates[MN][3];
vector<int> cordCompress;
set<int> preCordCompress; // of course it needs cordinate compression

int segtree[MN*2], segtree2[MN*2];
int lined[MN], lined2[MN];

// past the base array is the number of segments that they can touch

struct update {
    int x; // what x value the update happens at
    int segNum; // which segment it is (useful for sets)
    int upType; // update type (1 for remove, 0 for add)
};

// I don't think I know enough c++ to write this during the ccc or something where I can't use my old code/ the internet
struct CompareXValues { // Why is the & after const ???
    bool operator()(update const& update1, update const& update2) {return update1.x > update2.x;}
};


// val is -1, 1
// idx is 0 to N
void updateSegtree(int idx, int val) {
    lined[idx]+=val;
    idx+=MN;
    if(lined[idx-MN]) segtree[idx] = 1;
    else segtree[idx] = 0;
    idx /= 2;
    while (idx >= 1) {
        segtree[idx] = segtree[idx*2] + segtree[idx*2+1];
        idx/=2;
    }
}

void updateSegtree2(int idx, int val) {
    lined2[idx]+=val;
    idx+=MN;
    if(lined2[idx-MN]) segtree2[idx] = 1;
    else segtree2[idx] = 0;
    idx /= 2;
    while (idx >= 1) {
        segtree2[idx] = segtree2[idx*2] + segtree2[idx*2+1];
        idx/=2;
    }
}



int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    // prio queue!
    priority_queue<struct update, vector<update>, CompareXValues> updates;
    for (int t = 0; t < T; t++) {
        //reset
        for (int i = 0; i < MN*2; i++) {
            segtree[i] = 0;
            segtree2[i] = 0;
        }
        cordCompress.clear();
        preCordCompress.clear();

        // start
        int N;
        cin >> N;
        set<int> curLines = {};
        for (int i = 1; i <= N; i++) {
            int a, b;
            cin >> a >> b;
            b++;
            preCordCompress.insert(a); // precompression, not sure how to not use precompression
            preCordCompress.insert(b);
            update temp = {a, i, 1};
            updates.push(temp);
            temp = {b, i, 0};
            updates.push(temp);
        }
        for (auto i: preCordCompress) cordCompress.pb(i);
        sort(cordCompress.begin(), cordCompress.end()); // compression done

        // Create and restore the pq
        int counter = 0;
        while(!updates.empty()) {
            lupdates[counter][0] = updates.top().x;
            lupdates[counter][1] = updates.top().segNum;
            lupdates[counter][2] = updates.top().upType;
            updates.pop();
            counter++;
        }
        for(int i = 0; i < N*2; i++) {
            update temp = {lupdates[i][0],lupdates[i][1],lupdates[i][2]};
            updates.push(temp);
        }

        int starting = 1, ans = -1;
        // pq
        while (!updates.empty()) { // go through the line sweep
            int x = updates.top().x;
            int segNum = updates.top().segNum;
            int upType = updates.top().upType;
            updates.pop();
            if (upType) updateSegtree(segNum, 1);
            else updateSegtree(segNum, -1);

            // ONLY ONCE PER LINE, AFTER ALL UPDATES
            if (!updates.empty()){
                if (updates.top().x == x) {
                    starting++;
                    continue;
                }
            }

            // Set up for secondary line sweep.
            for(int i = 0; i < MN*2; i++) segtree2[i] = segtree[i];
            for(int i = 0; i < MN; i++) {
                lined2[i] = lined[i]*2;
            }

            priority_queue<struct update, vector<update>, CompareXValues> updates2;
            for(int i = starting; i < N*2; i++) {
                update temp = {lupdates[i][0],lupdates[i][1],lupdates[i][2]};
                updates2.push(temp);
            }
            // inside loop of line sweep
            while (!updates2.empty()) { // go through the line sweep
                int x2 = updates2.top().x;
                int segNum2 = updates2.top().segNum;
                int upType2 = updates2.top().upType;
                updates2.pop();

                if (upType2) updateSegtree2(segNum2, 1); // if its a add type update add
                else updateSegtree2(segNum2, -1); // else erase the value
                if (!updates2.empty()){
                    if (updates2.top().x != x2) {
                        if(segtree2[1] > ans) {
                            ans = segtree2[1];
                        }
                    }
                }
                else if(segtree2[1] > ans) ans = segtree2[1];
            }
            starting++;
        }
        cout << "Case " << t+1 << ": " << ans << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
1
4
1 5
1 6
1 7
8 10




4
5
2 3
1 3
1 5
3 4
4 5
5
1 2
1 3
2 3
1 4
1 5
4
1 5
1 6
1 7
8 10
3
1 2
3 4
5 6

*/















// // https://dmoj.ca/problem/dmopc15c6p6
// // Look at this person, they can't even solve 7p problems (-.- )

// // adj arr + bfs
// // I'm guessing time complexity is O(N^2MlogN)
// // for running bfs, N times

// // vs code, me vs my garbage code
// #include <bits/stdc++.h>
// #define ll long long
// // #define int long long
// #define endl "\n"
// #define pb(x) push_back(x)
// #define mp(x, y) make_pair(x, y)
// using namespace std;
// const int INF = 0x3f3f3f3f;
// const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 1500 + 3;

// vector<int> adj[MN];
// set<int> ans[MN];
// bool vis[MN];

// void bfs(int start, int maxDist) {
//     priority_queue<pair<int, int>> pq;
//     vis[start] = true;
//     pq.push(mp(0, start));
//     while (!pq.empty()) {
//         int dist = pq.top().first;
//         int node = pq.top().second;
//         pq.pop();
//         for (int next: adj[node]) {
//             if (vis[next]) continue;
//             vis[next] = true;
//             ans[start].insert(next);
//             dist++;
//             if (dist < maxDist) pq.push({dist, next});
//         }
//     }
// }

// int main() {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int M, N, K, a, b;
//     cin >> N >> M >> K;
//     for (int i = 0; i < M; i++) {
//         cin >> a >> b;
//         a--;
//         b--;
//         adj[a].pb(b);
//         adj[b].pb(a);
//     }
//     for (int i = 0; i < N; i++) {
//         for (int z = 0; z < MN; z++) vis[z] = false;
//         bfs(i, K);
//     }
//     // type adj[i] instead of ans[i] dammit :(
//     for (int i = 0; i < N; i++) cout << ans[i].size() + 1 << endl; // +1 for self I guess

//     return 0;
// }
// // You need to just AC more (this is now free motivation)

// // And now I'm staring wondering why I'm wrong lmao
// // Oh the overconfidence

// /*
// 10 8 1
// 1 2
// 2 3
// 3 4
// 4 5
// 5 7
// 5 8
// 5 9
// 5 10

// */