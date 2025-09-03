// https://dmoj.ca/problem/dmopc22c5p4
// Haven't done any programming for a while so I'll probably fail. . .
// Aw man floating points. . . bounce on a non-integer. . . AHHHHHH
// How do I approach this? float points seem like they mess everything up
// |
//y|
// |
// -------------
//      x
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

const int INF = 0x3f3f3f3f;
const int MN = 0;

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int, N, M, D, X, Y, T;
    cin >> T;
    for (int t = 0; t < T; t++) {
        cin >> N >> M >> D >> X >> Y;
        float curx = D, cury = 0;
        int dirx = -1, diry = 1, time = 0; // Direction, up right
        float incrementx = dirx/X, incrementy = diry/Y;
        bool vis[MN][2]; // visited the edges (0 for top) (1 for bottom)
        bool visy[MN][2]; // visited for (0 for left) (1 for right)
        while (true){
            time++;
            curx += incrementx;
            cury += incrementy;
            curx = round(curx); // Not sure about this
            cury = round(cury);
            if (curx == 0 || curx == M) { // inverses
                if (curx == 0) {
                    if (vis[cury][0] == true) break;
                    vis[cury][0] == true; // say it's visited
                }
                if (curx == M) {
                    if (vis[cury][1] == true) break;
                    vis[cury][1] == true;
                }
                dirx *= -1;
                incrementx = dirx/X;
            }
            if (cury == 0 || curx == N) {
                if (cury == 0) {
                    if (vis[curx][0] == true) break;
                    vis[curx][0] == true; // say it's visited
                }
                if (cury == M){
                    if (vis[curx][1] == true) break;
                    vis[curx][1] == true;
                }
                diry *= -1;
                incrementy = diry/Y;

            }

        }
    }
    return 0;
}


/*
new idea what if you only track distance from wall because time the wall is the only thing that matters
eg
posX, posY is the current cords
timeX, timeY is the time to move that far
next_timex  =
if X is moving up, posX * timeX
if X is moving down (M - posX) * timeX
next_timey  =
then same for y
if moving left posY * timeY
if moving right (N - posY) * timeY

then take the min of next_timex, next_timey
then move the ball to that place,


*/


// You need to just AC more (this is now free motivation)