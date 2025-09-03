// https://dmoj.ca/problem/ccc23s4
// Sub 2, Dijkstra's

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MN = 2e3 + 3;

struct edge {
    int a; // connects a, b
    int b;
    int l; // length of edge
    int c; // cost to mantain

    bool operator<(edge e) {
        return c < e.c; // sub 1 has a len of 0
    }
};
vector<edge> edges;
int dsu[MN];


int find(int a) {
    if(dsu[a] < 0) return a;
    dsu[a] = find(dsu[a]);
    return dsu[a];
}


int merge(int a, int b) {
    a = find(a);
    b = find(b);
    if(a == b) return 0;
    if(dsu[a] > dsu[b]) swap(a, b);
    dsu[a] += dsu[b];
    dsu[b] = a;
    return 1;
}


int dijk(int a) {

}

int32_t main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    memset(dsu, -1, sizeof(dsu));
    int N, M;
    cin >> N >> M;
    for(int i = 0; i < M; i++){
        int a, b, c, l;
        cin >> a >> b >> l >> c;
        edges.push_back((edge){a, b, l, c});
    }
    sort(edges.begin(), edges.end());
    int tot = 0;
    for(int i = 0; i < M; i++) {
        auto[a, b, l, c] = edges[i];
        tot += merge(a, b) * c;
    }
    cout << tot << endl;

    return 0;
}


// g++ ccc23s4.cpp && ./a.out
















// // https://dmoj.ca/problem/ccc23s4

// // oh no
// // sub 2 is checking every edge to see it if can be removed

// #include <bits/stdc++.h>
// #define ll long long
// // #define int long long
// #define endl "\n"
// #define pb(x) push_back(x)
// #define mp(x, y) make_pair(x, y)
// using namespace std;
// const int INF = 0x3f3f3f3f;
// const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 2003;

// int costs[MN][MN], minDist[MN][MN], dist[MN], dijkCost[MN];
// vector<pair<int, int>> adj[MN]; // connection to, cost

// // struct queued {
// //     int dis;
// //     int node;
// //     int cost;
// // };

// // struct customPq {
// //     bool operator()(queued const& queued1, queued const& queued2) {return queued1.dis > queued2.dis;}
// // };

// int dijkstra(int start, int end, int cost) { // check if there is a shorter path between start and end without using the edge between start and end.
//     for(int i = 0; i < MN; i++) {
//         dijkCost[i] = 0;// not needed?
//         dist[i] = INF;
//     }
//     priority_queue<pair<int, int>> pq;
//     pq.push({0,start});
//     dist[start] = 0;
//     while(!pq.empty()) {
//         auto [dis, node] = pq.top(); // distance, node, cost
//         pq.pop();
//         if(dis > dist[node]) continue;
//         for (auto [dis2, node2]: adj[node]) {
//             // NOT USING the edge between start and end
//             if(node == start && node2 == end) continue;
//             if (dis2+dis >= dist[node2]) continue;
//             // cout << "at " << node2 << " from " << node << endl;
//             dist[node2] = dis2+dis;
//             dijkCost[node2] = dijkCost[node] + costs[node][node2];
//             pq.push({dis2+dis, node2});
//         }
//     }
//     cout << "Start " << start << " end " << end << " dist is " << dist[end] << endl;
//     if(dist[end] <= minDist[start][end]) return -1;
//     if(dist[end] > minDist[start][end]) return 1;
//     // equal
//     // if(dijkCost[end] <= cost) return 1; // the cost is less than but same dist
//     // return -1;

// }


// int main() {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int N, M, tot = 0;
//     cin >> N >> M;
//     for (int i = 1; i <= M; i++) {
//         int a, b, l, c;
//         cin >> a >> b;
//         cin >> minDist[a][b] >> costs[a][b];
//         costs[b][a] = costs[a][b];
//         minDist[b][a] = minDist[a][b];
//         adj[a].push_back({b, minDist[a][b]});
//         adj[b].push_back({a, minDist[a][b]});
//         tot += costs[a][b];
//     }
//     cout << tot << endl;
//     for(int i = 0; i < N; i++) {
//         for(auto [node, dis]: adj[i]) {
//             cout << i <<" connects to " << node << " distance is " << dis << endl;
//             if(dijkstra(node, i, costs[node][i]) == -1) {
//                 tot -= costs[i][node];
//                 cout << "Removed edge " << node << " to " << i << " costing " << endl;
//             }
//         }
//     }
//     cout << tot << endl;

//     return 0;
// }
// // You need to just AC more (this is now free motivation)


// /*
// 5 7
// 1 2 15 1
// 2 4 9 9
// 5 2 5 6
// 4 5 4 4
// 4 3 3 7
// 1 3 2 7
// 1 4 2 1



// output:
// 25
// */