// https://dmoj.ca/problem/aac2p3

// Binary Search part 3
// probably bfs

// spaghetti code has been made. . . 
#include <iostream>
#include <queue>
using namespace std;
const int INF = 0x3f3f3f3;
const int MN = 1500 + 3;
const int MOVES[4][2] = {{1, 0},{-1, 0}, {0,-1}, {0,1}};
int N, M;

int graph[MN][MN]; // 1 blocked
int dis[MN][MN], pref[MN][MN];


bool blocked(int x1, int y1, int x2, int y2) { // indenumed at +1
    x1++; y1++; x2++; y2++;
    // cout << "from " << x1 << " " << y1 << " to " << x2 << " " << y2 << " is " << pref[x1][y2] - pref[x2][y1-1] - pref[x1-1][y2] + pref[x1-1][y1-1] << endl;
    // if(x2 == 6 && y2 == 7) cout << "from " << x1 << " " << y1 << " to " << x2 << " " << y2 << " is " << pref[x2][y2] << " - " <<  pref[x2][y1-1] << " - " << pref[x1-1][y2] << " + " << pref[x1-1][y1-1] << endl;
    return (pref[x2][y2] - pref[x2][y1-1] - pref[x1-1][y2] + pref[x1-1][y1-1]);
}

// if a size fits or not
// Start at num, num and try to move to N, M
// just a few extra checks, Since the bfs is moving the bottom right corner
int bfs(int num) { // number of ballons
    num--;
    // cout << "num " << num << endl;
    if(blocked(0,0,num,num)) return -1; // unusable

    for(int i = 0; i < MN; i++) for(int j = 0; j < MN; j++) dis[i][j] = INF;
    dis[num][num] = 0;
    queue<pair<int, int>> qu;
    qu.push({num, num});
    while(!qu.empty()) {
        auto [x, y] = qu.front();
        // cout << "at " << x << " " << y << endl;
        qu.pop();
        for(auto[cx,cy]: MOVES) {
            int x2 = x + cx, y2 = y + cy;
            // cout << "at " << x2 << " " << y2 << endl;
            if(x2 - num < 0 || y2 - num < 0 || y2 >= M || x2 >= N) continue;
            // cout << "not OoB" << endl;
            if(blocked(x2-num, y2-num, x2, y2)) continue;
            // cout << "not blocked" << endl;
            if(dis[x2][y2] != INF) continue;
            // if(x2 == 5 && y2 == 6) cout <<"block val " << blocked(x2-num, y2-num, x2, y2)<< "from " << x << " " << y  << endl;
            // if(num == 1) cout << "not visited" << endl;
            dis[x2][y2] = dis[x][y] + 1;
            qu.push({x2, y2});
        }
    }
    // cout << dis[N-1][M-1] << " is the dist of " << num << endl;
    if(dis[N-1][M-1] == INF) return -1;
    return dis[N-1][M-1];
}


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            char temp;
            cin >> temp;
            if(temp == 'X') graph[i][j] = 1;
        }
    }
    // gen a 2d prefinum indenumed at +1
    pref[1][1] = graph[0][0];
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            pref[i][j] = pref[i-1][j] + pref[i][j-1] - pref[i-1][j-1] + graph[i-1][j-1];
        }
    }

    int l = 1, h = 1;
    for(int i = 0; i < M; i++) {
        if(!graph[0][i]) h = i+1;
        else break;
    }
    int h2 = 0;
    for(int i = 0; i < N; i++) {
        if(!graph[i][0]) h2 = i+1;
        else break;
    }
    h = min(h2, h);

    int mid = l + (h-l)/2;
    while(l < h) {
        // cout << "low " << l << " mid " << mid  << " high " << h << endl;
        int result = bfs(mid);
        if(result == -1) h = mid;
        else l = mid + 1;
        mid = l + (h-l)/2;
    }
    // cout << "mid " << mid << "" << bfs(mid) << "<<??"<< endl;
    if(bfs(mid) == -1) cout << mid-1 << endl;
    else cout << mid << endl;
    // cout << mid << endl;


    // for(int i = 0; i <= N; i ++) {
    //     for(int j = 0; j <= M; j++) {
    //         cout << pref[i][j] << " " ;
    //     }
    //     cout << endl;
    // }
    // int x2 = 6;
    // int y2 = 7;
    // int num = 1; // (Checks a 2 by 2 square)
    // int x1 = x2-num;
    // int y1 = y2-num;
    // cout << "Checked " <<  pref[x2][y2] << " - " <<  pref[x2][y1-1] << " - " << pref[x1-1][y2] << " + " << pref[x1-1][y1-1] << endl;


    return 0;
}
/*
6 7
OXOOOXO
OXOXOOO
OXOXOOO
OXOXOOO
OXOXOOO
OOOXOOO


6 7
OOOOOXO
OOOOOOX
OOOXOOX
OOOXOOX
OOOXOOX
OOOXOOO


*/