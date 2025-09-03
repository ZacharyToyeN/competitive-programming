// https://dmoj.ca/problem/dmopc20c4p3

// Line sweep Q1 from slides
// Also "Balint Recommend to learn coordinate compression" - me
// ah i see I do need it
// Template line sweep? + Binary search?
// What is the best data structure to store the array available in? Vector?
// input is end point (x, y)

// O(NlogN+logN + MlogM + logM) ????
 
// EVERYTHING IS A SEGTREE THERE IS NO ESCAPE

// Use a segtree as the data structure, query using a binary search on cordinate compression
//
#include <bits/stdc++.h>
// #define ll long long
#define int long long
#define endl "\n"
#define mp make_pair
using namespace std;

const int INF = 0x3f3f3f3f;
// const int MN = 2e5 + 5;
const int MN = 2 << 18; // Needs enough memory

int segtree[MN * 2];
// query
int query(int l, int r, int sl, int sr, int index) {
    // cout << "l: " << l << " r: " << r << " sl: " << sl << " sr: " << sr << " index: " << index << endl;
    if (l <= sl && r >= sr) {
        // cout << "Return of " << segtree[index] << endl;
        return segtree[index];
    }
    if (r <= sl || l >= sr) return 0;
    int mid = (sl + sr) / 2;
    int re = query(l, r, sl, mid, index * 2) + query(l, r, mid, sr, index * 2 + 1);
    // cout << "idx " << index << " is returning " << re << endl;
    return re;
}
// update
// Now it works
void update(int index, int val){
    index += MN;
    segtree[index] = val;
    // cout << "Updating " << index << " to " << segtree[index] << endl;
    while (index > 1) {
        segtree[index / 2] = segtree[index] + segtree[index ^ 1];
        index /= 2;
        // cout << "New segtree[" << index << "]: " << segtree[index] << endl;

    }
}


// Do a binary search on a array "arr[]" with "right" elements for the first element > "height", then return the index
// This is my query function
int binary_search(int height, vector<int> arr, int right) {
    int left = 0;
    int mid = right / 2; // lets see if I've forgotten binary search
    while (left + 1 < right) { // When left >= right + 1 (pointers are right beside eachother)
        if (height > arr[mid]) left = mid; // only right half
        else if (height < arr[mid]) right = mid; // only left half
        else return mid + 1; // height == arr[mid]
        mid = (left + right) / 2;
    }

    if(height >= arr[mid]) return mid + 1;
    else return mid;
}


// Yes yes I should use just 1 queue but not sure how to keep the queries ahead of the updates
// Ha ha. . . frick now there are 3 prio queues
priority_queue<pair<int, int>> updates;
priority_queue<pair<int, int>> queries;
vector<int> lines; // possible lines where it could intersect at, aka roombas
priority_queue<pair<int, int>> cords; // now introducing the real thing, store cords to be sorted
int total = 0;

unordered_map<int, int> cord_compression; // idk
vector<int> sorted_stuff; // my 'cordinate compression' idk how to do this map 1 value to another

int32_t main () {
    cin.sync_with_stdio(0); cin.tie(0);

    int N, M;
    cin >> N >> M;
    for (int i = 0; i < N; i++){
        int x, y;
        cin >> x >> y;
        lines.push_back(y);
        sorted_stuff.push_back(y);
        updates.push(mp(-1*x, y)); // I assume it sorts by .first | x is THE LENGTH, UPDATES ARE BASED ON LENGTH
        segtree[MN + i] = 1; // set up segtree
        // Need a min prio queue
    }
    // Build the segtree
    for(int i = MN - 1; i > 0; i--) {
        segtree[i] = segtree[i * 2] + segtree[i * 2 + 1];
    }
    // for (int i = 0; i < MN * 2; i ++) if (segtree[i]) cout << "segtree[" << i << "]: " << segtree[i] << endl;


    // Get everything ready, needs to be sorted for binary search to work
    // sort(updates.begin(), updates.end());
    sort(lines.begin(), lines.end()); // Wait this works??? on pairs
    sort(sorted_stuff.begin(), sorted_stuff.end()); // 1 maps to the first number 2 to the second

    for(int i = 0; i < M; i++) {
        int x, y;
        cin >> x >> y;
        cords.push(mp(x*-1, y));
    }

    // while (!updates.empty()) {
    //     cout << "Updates " << updates.top().first << " " << updates.top().second << endl;
    //     updates.pop();
    // }
    // for (int z = 0; z < lines.size(); z++) cout << "Lines " << lines[z] << endl;
    // for (int z = 0; z < cords.size(); z++) cout << "Cords " << cords[z].first << " " << cords[z].second << endl;

    // This will make it easier
    // Updates (How far the roomba goes, what line the roomba is on)
    // Lines (All the lines that roombas still are on)
    // Cords (Order/ Distance from left wall, Distance it will travel)

    // for (int i = 0; i < sorted_stuff.size(); i++) cout << "Sorted stuff[" << i << "]: " << sorted_stuff[i] << endl;

    while(cords.size() && !updates.empty()) { // While I still have cords and boombas that could intersect
        if (cords.top().first * -1 <= updates.top().first * -1) {
            auto up_to = upper_bound(sorted_stuff.begin(), sorted_stuff.end(), cords.top().second) - sorted_stuff.begin(); // up to the ith roomba
            cout << "up_to wants to go up to index " << up_to << " And top of updates is " << cords.top().second << endl;
            total += query(0, up_to, 0, MN, 1);
            // total += binary_search(cords.top().second, lines, lines.size());
            cords.pop(); // remove the first element
        }
        else { // cords[0].first > updates[0].first, update the lines
            // int removal = binary_search(updates.top().second, lines, lines.size()) - 1; // binary search removal to make it logN would be faster ig
            // lines.erase(lines.begin() + removal);
            auto to_updated = lower_bound(sorted_stuff.begin(), sorted_stuff.end(), updates.top().second) - sorted_stuff.begin(); // up to the ith roomba
            cout << "Removing " << to_updated << " Which has a len of " << updates.top().first << endl;
            update(to_updated, 0);
            // cout << "Want to update " << to_updated << endl;
            updates.pop();
            // cout << "AFTER UPDATE" << endl;
            // for (int i = 0; i < MN * 2; i ++) if (segtree[i]) cout << "segtree[" << i << "]: " << segtree[i] << endl;
            // lines.erase(lines.find(lines.begin(), lines.end(), updates.top().second));
        }
        cout << "Total is now " << total << endl;
    }
    cout << total << endl;

    // cout <<segtree[100003] << " " <<  segtree[200007] << " "  << segtree[200006] << endl;

    return 0;
}

/* Thinking

5 ------|--
4   |   |
3 --|-- |   |
2 --|---|---|--
1 --|   |   |  |
  123456789ABCDEFG
4 4
2 1
13 2
5 3
9 5
3 4
7 5
11 3
14 1

Expected Output: 5
Flatten then roombas to how many are active
keep a array of the current roombas
[1, 2, 3, 5]
To query run binary searchs on it and then it intersect i times
here i is the final index when the binary search is done
every update is
1. Query stuff - binary search length into array of cur roomba highest to find intersections
2. Update lines - linesweep (prio queue + update bounds on array)

*/