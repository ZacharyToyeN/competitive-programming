# https://dmoj.ca/problem/dmopc13c3p3
# Ahh BFS but in 2d
"""# Idea:
- Make a 2d adj_array
- other wise use basic array queue, and visited
- Starting point is the top left corner
"""
import sys
all_data = sys.stdin.read().split('\n')
# all_data = ['4 3','3 6 4 9','7 1 2 3','7 7 2 2','7 7 1 5','']
letters = list(map(int, all_data[0].split()))
AS = letters[0] # Array size
MC = letters[1] # Max change in elevation up or down
tmap = [x.split() for x in all_data[1:-1]] # topography map
for i in range(AS):
    for j in range(AS):
        tmap[i][j] = int(tmap[i][j]) # Convert to int, still don't know the 1 liner list comp for this

adj_arr = [[[] for _ in range(AS)] for _ in range(AS)]
queue, visited = [(0, 0)], [[False for _ in range(AS)] for _ in range(AS)]
visited[0][0] = True
#print(tmap,adj_arr,queue,visited)
"""
[0 1 2]
[3 4 5]
[6 7 8]
i = Row
j = Column
[1][1] = 4
[pos4 - 1][pos4] = 1
[pos4][pos4 + 1] = 5
[pos4][pos4 - 1] = 3
[pos4 + 1][pos4] = 7
"""

for row in range(AS):
    for column in range(AS):
        for i, j in ((-1, 0), (0, 1), (1, 0), (0, -1)): #clockwise starting from north
            if (row + i >= 0) and (row + i < AS) and (column + j >= 0) and (column + j < AS): # Edge cases (corners, and edges), don't feel like making it a guard clause
                #print(row+i,column+j,AS)
                #print(row, column, row+i,column+j,abs(tmap[row + i][column + j] + tmap[row][column]))
                if abs(tmap[row + i][column + j] - tmap[row][column]) <= MC:
                    #print("Diff", adj_arr[row][column], adj_arr[row + i][column + j])
                    if (row + i, column + j) not in adj_arr[row][column]: # So not to repeat
                        adj_arr[row][column].append((row + i, column + j))
                    if (row, column) not in adj_arr[row + i][column + j]: # Connections both ways
                        adj_arr[row + i][column + j].append((row, column))
for x in adj_arr:
    print(x)
#print(adj_arr)
while queue:
    for adj_place in adj_arr[queue[0][0]][queue[0][1]]:
        #print(adj_place)
        if visited[adj_place[0]][adj_place[1]] == False:
            visited[adj_place[0]][adj_place[1]] = True
            queue.append((adj_place[0], adj_place[1]))

    queue.pop(0)
print(visited)
if visited[AS - 1][AS - 1] == True or AS == 1:
    print('yes')
else:
    print('no')




"""
c++ solution


// 1:44
// Wait am i stupid?
// bits/stdc++ is bad practice?
#include <algorithm>
#include <iostream>
#include <queue>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 1500 + 3;
const int MOVES[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

int graph[MN][MN], vis[MN][MN];
int N, H;
bool bfs(int h) {
    std::queue<pair<int, int>> qu;
    qu.push({0, 0});
    vis[0][0] = true;
    while(!qu.empty()) {
        auto [x, y] = qu.front();
        qu.pop();
        for(auto[cx, cy]: MOVES) {
            int x2 = x + cx, y2 = y + cy;
            if(x2 < 0 || y2 < 0 || y2 >= N || x2 >= N) continue;
            if(vis[x2][y2]) continue;
            if(abs(graph[x2][y2] - graph[x][y]) > h) continue;
            vis[x2][y2] = true;
            qu.push({x2, y2});
        }
    }
    if(vis[N-1][N-1]) return true;
    return false;
}

int main() {
    std::cin.sync_with_stdio(0); std::cin.tie(0);
    // int N, H;
    std::cin >> N >> H;
    for(int i = 0; i < N; i++) for(int j = 0; j < N; j++) std::cin >> graph[i][j];
    if(bfs(H)) cout << "yes" << endl;
    else cout << "no" << endl;
    return 0;
}
// You need to just AC more (this is now free motivation)
"""