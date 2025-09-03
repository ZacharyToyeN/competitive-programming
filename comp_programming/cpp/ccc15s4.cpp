// https://dmoj.ca/problem/ccc15s4


// tracking distance and also hull thickness
// so dist[i][j] is the time it took and j is the thickness left at island i
// don't follow a route if, there is a hull with more thickness and less than or equal distance

// Adjancey matrix is probably better here due to there being 10 times more paths than islands
// change if this fails on time

// Didn't consider the starting amount of thickness
#include <bits/stdc++.h>

using namespace std;

const int MN = 2e3 + 4;
const int INF = 0x3f3f3f3f;

int dist[MN][200+3];
int K, N, M;

struct path {
    int toNode; // destination of the route
    int time; // The amount of time it takes to use the route
    int damage; // hull damage taken by using the route
};
vector<path> adj[MN];

struct queued {
    int node; // where the boat is
    int time; // how much time passed
    int hull; // how much hull thickness is left

    // Why is this a const, why is a reference?
    bool operator<(const queued& q1) const{ // <- why is const there
        return time < q1.time;
    }
};


// probably a better way with a lower time complexity using some data structure.
// Finds if there is a path that has already gone through island with more thickness and less time spent
bool goOn(int island, int thickness, int time) {
    if(thickness <= 0) return false;
    for(int i = thickness; i <= 200 + 3; i++) {
        if(dist[island][i] <= time) return false;
    }
    return true;
}


void dijkstra(int start, int end, int hullStart) {
    for(int i = 1; i <= 203; i++) dist[start][i] = 0;
    priority_queue<struct queued, vector<struct queued>> pq;
    pq.push((queued){start, 0, hullStart});

    while(!pq.empty()) {
        auto[node, time, hull] = pq.top();
        pq.pop();

        for(auto[nextNode, timeSpent, damage]: adj[node]) {
            int newHull = hull - damage;
            int newTime = time + timeSpent;
            if(!goOn(nextNode, hull - damage, newTime)) continue;
            dist[nextNode][newHull] = newTime;
            pq.push((queued){nextNode, newTime, newHull});
        }
    }


    int ans = INF;
    for(int i = 0; i <= K; i++) ans = min(ans, dist[end][i]);
    if(ans == INF) cout << -1 << endl;
    else cout << ans << endl;
}


int main() {
    int start, end;
    cin >> K >> N >> M;
    for(int i = 0; i < M; i++) {
        int a, b, k, h;
        cin >> a >> b >> k >> h;
        adj[a].push_back((path){b, k, h});
        adj[b].push_back((path){a, k, h});
    }
    cin >> start >> end;


    for(int i = 0; i < MN; i++){
        for(int j = 0; j < 203; j++) {
            dist[i][j] = INF;
        }
    }

    dijkstra(start, end, K);

    // for(int i = 0; i <= N; i++){
    //     for(int j = 0; j < K; j++) {
    //         if(dist[i][j] == INF) cout << "X ";
    //         else cout << dist[i][j] << " ";
    //     }
    //     cout << endl;
    // }

    return 0;
}
// You need to just AC more