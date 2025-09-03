// https://dmoj.ca/problem/uacc1p3

// No error ?!!?!??! probably fails then
#include <bits/stdc++.h>

using namespace std;
// just bfs brute force
const int MN = 8 + 2;
const int MOVES[4][2] = {{1,1},{-1,1},{-1,-1},{1,-1}};
int board[MN][MN]; // 0: empty, 1: beth, 2: opp

struct qued {
    int x;
    int y;
    int num;
    vector<pair<int, int>> used;
};

bool isIn (int x, int y, vector<pair<int, int>> used) {
    for(int i = 0; i < used.size(); i++) {
        if(used[i].first == x && used[i].second == y) return true;
    }
    return false;
}

int best(int startx, int starty) {
    int ans = 0;
    queue<qued> qu;
    qued temp = {startx, starty, 0, {}};
    qu.push(temp);
    while(!qu.empty()) {
        int x = qu.front().x;
        int y = qu.front().y;
        int num = qu.front().num;
        vector<pair<int, int>> used = qu.front().used;
        qu.pop();

        for(auto [cx, cy]: MOVES) {
            int x2 = cx + x;
            int y2 = cy + y;
            if(x2 < 0 || y2 < 0 || y2 >= 8 || x2 >= 8) continue;
            if(board[x2][y2] != 2) continue; // not a enemy piece
            if(isIn(x2, y2, used)) continue; // very brute force "Use bitmap!!!" - probably someone i know
            used.push_back({x2, y2});
            x2 += cx;
            y2 += cy;
            if(x2 < 0 || y2 < 0 || y2 >= 8 || x2 >= 8) {
                used.erase(used.cend() - 1);
                continue;
            }
            if(board[x2][y2] != 0) {
                used.erase(used.cend() - 1);
                continue;
            }
            temp = {x2, y2, num+1, used};
            if(num + 1 > ans) ans = num + 1;
            qu.push(temp);
            used.erase(used.cend() - 1);
        }
    }


    return ans;
}

int main() {
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            char a;
            cin >> a;
            if (a == '.') board[i][j] = 0;
            else if (a == 'A') board[i][j] = 1;
            else board[i][j] = 2;
        }
    }
    int bestest = 0;
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(board[i][j] == 1) {
                bestest = max(bestest, best(i, j));
            }
        }
    }
    cout << bestest << endl;


    return 0;
}