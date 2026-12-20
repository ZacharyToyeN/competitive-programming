// https://cses.fi/problemset/task/1192

// why WA ?
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define pb(x) push_back(x)
#define mp(x, t) make_pair(x, t)
using namespace std;
const int INF =  0x3f3f3f3f;
// const int INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e3 + 5;
const int MOVES[4][2] = {    {-1, 0},
                      {0, -1},      {0, 1},
                             {1, 0}
};
const string direction[4] = {    "U",
                              "L",  "R",
                                 "D"
};

struct item {
    int x;
    int y;
    int dist;
    string instruct;
};

struct item makeItem(int x, int y, int dist, string instruct) {
    struct item temp;
    temp.x = x;
    temp.y = y;
    temp.dist = dist;
    temp.instruct = instruct;
    return temp;
}

class custom_compare {
    public:
        bool operator()(struct item first, struct item second){
            if(first.dist > second.dist) return true;
            else return false;
        }
};

int dis[MN][MN];
int graph[MN][MN];
int N, M, ans;
string dijkstra(int startx, int starty, int endx, int endy){
    string finalString;
    priority_queue<struct item, vector<struct item>, custom_compare> pq;
    pq.push(makeItem(startx, starty, 0, ""));
    while(!pq.empty()) {
        int x = pq.top().x;
        int y = pq.top().y;
        int dist = pq.top().dist;
        string instruct = pq.top().instruct;
        pq.pop();
        if(x == endx && y == endy) {
            finalString = instruct;
            break;
        }
        if (dis[x][y] <= dist) continue;
        dis[x][y] = dist;
        for (int i = 0; i < 4; i++) {
            int nextx = x + MOVES[i][0];
            int nexty = y + MOVES[i][1];
            if (nextx < 0 || nexty < 0 || nexty >= M || nextx >= N) continue; // out of bounds
            if (graph[nextx][nexty] == 1) continue; // wall
            pq.push(makeItem(nextx, nexty, dist + 1, instruct + direction[i]));
        }
    }
    return finalString;
}

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    char temp;
    int ax, ay, bx, by;
    cin >> N >> M;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            dis[i][j] = INF;
            cin >> temp;
            if (temp == '#') graph[i][j] = 1;
            else graph[i][j] = 0;
            if(temp == 'A') {
                ax = i;
                ay = j;
            }
            if (temp == 'B') {
                bx = i;
                by = j;
            }
        }
    }
    string ans = dijkstra(ax, ay, bx, by);
    int ansN = ans.length();

    if(ansN == 0) cout << "NO" << endl;
    else cout << "YES" << endl << ansN << endl << ans << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)