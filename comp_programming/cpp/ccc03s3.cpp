// https://dmoj.ca/problem/ccc03s3
// Strings become scary when I don't have Python
// giving up on my stupid index because I can't math
#include <bits/stdc++.h>
using namespace std;

int graph[26][26]; // make 2d array
bool visited[26][26]; // bools!
int main() {
    // Set up the graph with walls being 1 and empty space being 0
    int flooring, x, y; // it's a x by y sized space
    const pair<int, int> MOVES[4] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}}; // yes?


    cin >> flooring >> x >> y;
    string temp_line; // no longer angry
    // no idea how lists work in this place

    queue<pair<int, int>> qu; // do know pair now its like a dict???
    list<int> rooms; // the rooms that are found. Wonder if binary insertion would be faster than sorting at the end. . .

    for (int i = 0; i < x; i++){
        cin >> temp_line;
        for (int j = 0; j < y; j++){ // for every character in temp line
            // line 20 is breaking everything for me? Don't know how to dereference it without blowing up (pointer to start of array) == integer?
            if (temp_line[j]=='I') graph[i][j] = 1; // strcmp compares strings? push to the back of the list
            else graph[i][j] = 0;
        }
    }
    // for (int i = 0; i < x; i ++){
    //     for (int j = 0; j < y; j++){
    //         cout << graph[i][j];
    //     }
    //     cout << endl;
    // }

    // Go through every square
    for (int i = 0; i < x; i++){
        for (int j = 0; j < y; j++){
            cout << "(i, j) = ("<< i << ", " << j << ") graph[i][j] is " << graph[i][j] << " " << visited[i][j] << endl;
            if (graph[i][j] == 1 || visited[i][j] == true) continue;
            visited[i][j] = true;
            cout << "Not seen (i, j) = ("<< i << ", " << j << ") graph[i][j] is " << graph[i][j] << endl;
            // No idea why it checks the bottom of the graph no matter what
            // Running debug statements shows that graph[i][j] becomes equal to wierd things like 3830518597
            int total = 0;
            // bfs starts here
            qu.push({i, j}); // Ah frick I have to push an int not 2 ints (i + j*y) -> x, y = num%y, num//y


            while(!qu.empty()){ // stolen :)
                int r = qu.front().first; // column
                int c = qu.front().second; // row
                qu.pop();
                cout << "Wow this is row, column (" << r << ", " << c << ")" << endl;

                for (pair<int, int> d: MOVES){
                    int dx = d.first;
                    int dy = d.second;
                    int nx = r + dx;
                    int ny = c + dy;
                    cout << "NEW row, column (" << nx << ", " << ny << ")" << endl;
                    if(nx < 0 || nx >= x || ny < 0 || ny >= y || visited[nx][ny] == true || graph[nx][ny] == 1) continue;
                    cout << "NEW row, column (" << nx << ", " << ny << ")" << endl;
                    visited[nx][ny] = true; // ig bools lowercase then
                    total += 1;
                    qu.push({nx, ny});
                }
            }
            if (total != 0) {
                cout << "fail" << endl;
                rooms.push_back(total);
            }
        }
    }
    rooms.sort();
    rooms.reverse();
    int tot_rooms = 0;
    while (flooring > 0 && rooms.size() > 0) {
        for (int d: rooms){
            cout << "room "<< d << endl;
        }
        cout << flooring << endl;
        if (rooms.front() > flooring) break;
        flooring -= rooms.front() + 1; // why though?
        rooms.pop_front();
        tot_rooms += 1;
    }
    // If there is only 1 room, "rooms" should not be pluralized. metre(s) not meter(s)
    if (tot_rooms == 1) cout << tot_rooms << " room, " << flooring << " square metre(s) left over" << endl;
    else cout << tot_rooms << " rooms, " << flooring << " square metre(s) left over" << endl;

    return 0;
}


