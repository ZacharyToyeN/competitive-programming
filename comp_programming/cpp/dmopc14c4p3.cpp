// https://dmoj.ca/problem/dmopc14c4p3
// not just normal dp ? Maybe I'm not looking at it properly
// wait no dijsktra's should work
/

// Attempt 2? Swapped moves x and y which seems to be the problem
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF =  0x3f3f3f3f;
// const int INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1e3 + 5;
const int MOVES[3][2] = {{0,1}, {0, -1}, {1, 0}}; // right left down

int graph[MN][MN];
int dp[MN][MN];
int cost[MN][MN];

struct queued{
    int x;
    int y;
    int dist;
};

struct queued make_item(int x, int y, int dist) {
    struct queued temp;
    temp.x = x;
    temp.y = y;
    temp.dist = dist;
    return temp;
};
class custom_compare {
    public:
        bool operator()(struct queued first, struct queued second){
            if(first.dist > second.dist) return true;
            else return false;
        }
};
int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int L, D, X, Y;
    cin >> L >> D;
    for (int i = 0; i < D; i++) {
        for (int j = 0; j < L; j++) {
            cin >> graph[i][j];
        }
    }
    cin >> X >> Y;

    cost[0][0] = graph[0][0];
    priority_queue<struct queued, vector<struct queued>, custom_compare> pq;
    pq.push(make_item(0, 0, graph[0][0]));
    while(!pq.empty()) {
        int x = pq.top().x;
        int y = pq.top().y;
        int dist = pq.top().dist;
        // cout << "X " << x << " Y " << y << " dist " << dist << " pq size " << pq.size() << endl;
        pq.pop();
        for(auto move: MOVES) {
            int newx = move[0] + x; // L / R
            int newy = move[1] + y; // up down?
            if (newx < 0 || newy < 0 || newx >= D || newy >= L) continue;
            int new_distance = dist + graph[newx][newy];
            if (new_distance < cost[newx][newy] || cost[newx][newy] == 0) {
                if(newx == 3 && newy == 3) {
                    // cout << "Added x " << newx << " y " << newy << " dist " << new_distance << endl;
                    // cout << "From x " << x << " y " << y << endl;
                }
                cost[newx][newy] = new_distance;
                pq.push(make_item(newx, newy, new_distance));
            }
        }
    }
    // cout << "cost is " << endl; for (int i = 0; i < D; i++) {for (int j = 0; j < L; j++) {cout << cost[i][j] << " ";}cout << endl;}
    cout << cost[Y][X] << endl;

    // dp[0][0] = graph[0][0]; // starting point
    // for (int i = 1; i < L; i++) dp[0][i] = dp[0][i - 1] + graph[0][i]; // first row

    // for (int i = 1; i < D; i++) {
    //     for (int j = 0; j < L; j++) {
    //         dp[i][j] = d[i - 1][j] + graph[i][j]; // above
    //         if (j > 0) dp[i][j] = max(dp[i][j], dp[i][j - 1] + graph[i][j]); // left
    //         // right
    //         if (j < L-1) {
    //             dp[i][j] =
    //         }
    //     }
    // }


    return 0;
}
// You need to just AC more (this is now free motivation)

/*
2 3
9 9
1 1
9 100
1 2


4 1
1 2 3 4
3 0

6 6
5   5   5   5   1   5
5   1   1   5   100 5
1   5   5   100 5   5
1   100 100 2   1   1
5   5   1   5   5   1
9   9   9   9   9   100
3 3

Total 40
*/