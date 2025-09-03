// https://dmoj.ca/problem/segments

// Alright I got a terrible idea that won't work but I'm implementing it anyways.
// Time complexity should be at least O(NlogN)
// ok ok idea 3
// Keep a segment tree of the first line
// Then for every update of that segment tree run all possible values for the second line
// keep the updates in a sorted array

// Doesn't use linesweep though?????????? ok i guess it does

#include <bits/stdc++.h>
#define ll long long
#define int long long 
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 1e5 + 5; // needs 1e5
const int MN = 1 << 17; // segtree moment

int lupdates[MN*2][3]; // 2N long
vector<int> cordCompress;
set<int> preCordCompress; // of course it needs cordinate compression

int segtree[MN*2], segtree2[MN*2];
int lined[MN], lined2[MN];

// past the base array is the number of segments that they can touch

struct update {
    int x; // what x value the update happens at
    int segNum; // which segment it is (useful for sets)
    int upType; // update type (1 for remove, 0 for add)
};

// I don't think I know enough c++ to write this during the ccc or something where I can't use my old code/ the internet
struct CompareXValues { // Why is the & after const ???
    bool operator()(update const& update1, update const& update2) {return update1.x > update2.x;}
};


// val is -1, 1
// idx is 0 to N
void updateSegtree(int idx, int val) {
    lined[idx]+=val;
    idx+=MN;
    if(lined[idx-MN]) segtree[idx] = 1;
    else segtree[idx] = 0;
    idx /= 2;
    while (idx >= 1) {
        segtree[idx] = segtree[idx*2] + segtree[idx*2+1];
        idx/=2;
    }
}

void updateSegtree2(int idx, int val) {
    lined2[idx]+=val;
    idx+=MN;
    if(lined2[idx-MN]) segtree2[idx] = 1;
    else segtree2[idx] = 0;
    idx /= 2;
    while (idx >= 1) {
        segtree2[idx] = segtree2[idx*2] + segtree2[idx*2+1];
        idx/=2;
    }
}



int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    // prio queue!
    priority_queue<struct update, vector<update>, CompareXValues> updates;
    for (int t = 0; t < T; t++) {
        //reset
        for (int i = 0; i < MN*2; i++) {
            segtree[i] = 0;
            segtree2[i] = 0;
            lupdates[i][0] = 0;
            lupdates[i][1] = 0;
            lupdates[i][2] = 0;
        }
        for(int i = 0; i < MN; i++) {
            lined[i] = 0;
            lined2[i] = 0;
        }
        cordCompress.clear();
        preCordCompress.clear();

        // start
        int N;
        cin >> N;
        set<int> curLines = {};
        for (int i = 1; i <= N; i++) {
            int a, b;
            cin >> a >> b;
            b++;
            preCordCompress.insert(a); // precompression, not sure how to not use precompression
            preCordCompress.insert(b);
            update temp = {a, i, 1};
            updates.push(temp);
            temp = {b, i, 0};
            updates.push(temp);
        }
        for (auto i: preCordCompress) cordCompress.pb(i);
        sort(cordCompress.begin(), cordCompress.end()); // compression done

        // Create and restore the pq
        int counter = 0;
        while(!updates.empty()) {
            lupdates[counter][0] = updates.top().x;
            lupdates[counter][1] = updates.top().segNum;
            lupdates[counter][2] = updates.top().upType;
            updates.pop();
            counter++;
        }
        // for(int i = 0; i < N*2; i++) {
        //     update temp = {lupdates[i][0],lupdates[i][1],lupdates[i][2]};
        //     updates.push(temp);
        //     cout << "Update " << i << " is " << lupdates[i][0] << " " << lupdates[i][1] << " " << lupdates[i][2] << endl;
        // }

        int ans = -1;
        // pq


        for(int i = 0; i < N*2; i++) { // go through the line sweep
            int x = lupdates[i][0];
            int segNum = lupdates[i][1];
            int upType = lupdates[i][2];
            // cout << "Update at: " << x << " segment number " << segNum << " Update type: " << upType << endl;
            auto xVal = lower_bound(cordCompress.begin(), cordCompress.end(), x) - cordCompress.begin();
            if (upType) updateSegtree(segNum, 1);
            else updateSegtree(segNum, -1);



            // cout << "top " << segtree[1] << endl;
            // ONLY ONCE PER LINE, AFTER ALL UPDATES
            if (i != N*2-1){
                if (lupdates[i+1][0] == x) {
                    continue;
                }
            }
            // for(int i = 0; i < MN*2;i++) if(segtree2[i] != 0) {cout << "segtree[" << i << "] " << segtree2[i] << endl;}

            // cout << "run inside " << starting << endl;
            // Set up for secondary line sweep.
            for(int i = 0; i < MN*2; i++) segtree2[i] = segtree[i];
            for(int i = 0; i < MN; i++) {
                lined2[i] = lined[i]*2;
            }

            // inside loop of line sweep
            for(int j = i+1; j < N*2; j++) { // go through the line sweep
                int x2 = lupdates[j][0];
                int segNum2 = lupdates[j][1];
                int upType2 = lupdates[j][2];

                // cout << "Update at: " << x << " segment number " << segNum << " Update type: " << upType << endl;
                // auto xVal2 = lower_bound(cordCompress.begin(), cordCompress.end(), x2) - cordCompress.begin();
                if (upType2) updateSegtree2(segNum2, 1); // if its a add type update add
                else updateSegtree2(segNum2, -1); // else erase the value

                // cout << "Check " << starting -1 << " "<< x << " and " << updatenumber << " " << x2 << endl;
                // for(int i = 0; i < MN*2;i++) if(segtree2[i] != 0) {cout << "segtree2[" << i << "] " << segtree2[i] << endl;}

                // cout << "Looking at " << segtree2[1] << endl;
                if (j != N*2-1){
                    if (lupdates[j+1][0] != x2) {
                        if(segtree2[1] > ans) {
                            // cout << x << " " << segNum << " and " << x2 << " " << segNum2 << " max is now " << ans << endl;
                            // for(int i = 0; i < MN*2;i++) if(segtree[i] != 0) {cout << "segtree[" << i << "] " << segtree[i] << endl;}
                            ans = segtree2[1];
                        }
                    }
                }
                else if(segtree2[1] > ans) ans = segtree2[1];
                // cout << x << " " << segNum << " and " << x2 << " " << segNum2 << " max is now " << ans << " or " << segtree2[1] << endl;
                // if(segtree2[1] > ans) ans = segtree2[1];
                // cout << "tpi " << segtree2[1] << endl;
            }
        }

        // for(int i = 0; i < MN*2;i++) if(segtree[i] != 0) {cout << "segtree[" << i << "] " << segtree[i]  << " lined " << lined<< endl;}

        cout << "Case " << t+1 << ": " << ans << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)

/*
4
5
2 3
1 3
1 5
3 4
4 5
5
1 2
1 3
2 3
1 4
1 5
4
1 5
1 6
1 7
8 10
3
1 2
3 4
5 6


1
3
1 2
3 4
5 6
*/




/*
#include <bits/stdc++.h>
#define ll long long
#define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 1e5 + 5; // needs 1e5
const int MN = 1 << 17; // segtree moment

// int segmentPoints[MN][2];
int lupdates[MN][3];
vector<int> cordCompress;
set<int> preCordCompress; // of course it needs cordinate compression

int segtree[MN*2], segtree2[MN*2];
int lined[MN], lined2[MN];

// past the base array is the number of segments that they can touch

struct update {
    int x; // what x value the update happens at
    int segNum; // which segment it is (useful for sets)
    int upType; // update type (1 for remove, 0 for add)
};

// I don't think I know enough c++ to write this during the ccc or something where I can't use my old code/ the internet
struct CompareXValues { // Why is the & after const ???
    bool operator()(update const& update1, update const& update2) {return update1.x > update2.x;}
};


// val is -1, 1
// idx is 0 to N
void updateSegtree(int idx, int val) {
    lined[idx]+=val;
    idx+=MN;
    if(lined[idx-MN]) segtree[idx] = 1;
    else segtree[idx] = 0;
    idx /= 2;
    while (idx >= 1) {
        segtree[idx] = segtree[idx*2] + segtree[idx*2+1];
        idx/=2;
    }
}

void updateSegtree2(int idx, int val) {
    lined2[idx]+=val;
    idx+=MN;
    if(lined2[idx-MN]) segtree2[idx] = 1;
    else segtree2[idx] = 0;
    idx /= 2;
    while (idx >= 1) {
        segtree2[idx] = segtree2[idx*2] + segtree2[idx*2+1];
        idx/=2;
    }
}



int32_t main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int T;
    cin >> T;
    // prio queue!
    priority_queue<struct update, vector<update>, CompareXValues> updates;
    for (int t = 0; t < T; t++) {
        //reset
        for (int i = 0; i < MN*2; i++) {
            segtree[i] = 0;
            segtree2[i] = 0;
        }
        cordCompress.clear();
        preCordCompress.clear();

        // start
        int N;
        cin >> N;
        set<int> curLines = {};
        for (int i = 1; i <= N; i++) {
            int a, b;
            cin >> a >> b;
            b++;
            preCordCompress.insert(a); // precompression, not sure how to not use precompression
            preCordCompress.insert(b);
            update temp = {a, i, 1};
            updates.push(temp);
            temp = {b, i, 0};
            updates.push(temp);
        }
        for (auto i: preCordCompress) cordCompress.pb(i);
        sort(cordCompress.begin(), cordCompress.end()); // compression done

        // Create and restore the pq
        int counter = 0;
        while(!updates.empty()) {
            lupdates[counter][0] = updates.top().x;
            lupdates[counter][1] = updates.top().segNum;
            lupdates[counter][2] = updates.top().upType;
            updates.pop();
            counter++;
        }
        for(int i = 0; i < N*2; i++) {
            update temp = {lupdates[i][0],lupdates[i][1],lupdates[i][2]};
            updates.push(temp);
            // cout << "Update " << i << " is " << lupdates[i][0] << " " << lupdates[i][1] << " " << lupdates[i][2] << endl;
        }

        int starting = 1, ans = -1;
        // pq
        while (!updates.empty()) { // go through the line sweep
            int x = updates.top().x;
            int segNum = updates.top().segNum;
            int upType = updates.top().upType;
            updates.pop();
            // cout << "Update at: " << x << " segment number " << segNum << " Update type: " << upType << endl;
            auto xVal = lower_bound(cordCompress.begin(), cordCompress.end(), x) - cordCompress.begin();
            if (upType) updateSegtree(segNum, 1);
            else updateSegtree(segNum, -1);

            // cout << "top " << segtree[1] << endl;
            // ONLY ONCE PER LINE, AFTER ALL UPDATES
            if (!updates.empty()){
                if (updates.top().x == x) {
                    starting++;
                    continue;
                }
            }

            // cout << "run inside " << starting << endl;
            // Set up for secondary line sweep.
            for(int i = 0; i < MN*2; i++) segtree2[i] = segtree[i];
            for(int i = 0; i < MN; i++) {
                lined2[i] = lined[i]*2;
            }

            priority_queue<struct update, vector<update>, CompareXValues> updates2;
            for(int i = starting; i < N*2; i++) {
                // cout << "Update " << i << " is " << lupdates[i][0] << " " << lupdates[i][1] << " " << lupdates[i][2] << endl;
                update temp = {lupdates[i][0],lupdates[i][1],lupdates[i][2]};
                updates2.push(temp);
            }
            int updatenumber = starting;// debug
            // inside loop of line sweep
            while (!updates2.empty()) { // go through the line sweep
                int x2 = updates2.top().x;
                int segNum2 = updates2.top().segNum;
                int upType2 = updates2.top().upType;
                updates2.pop();

                // cout << "Update at: " << x << " segment number " << segNum << " Update type: " << upType << endl;
                auto xVal2 = lower_bound(cordCompress.begin(), cordCompress.end(), x2) - cordCompress.begin();
                if (upType2) updateSegtree2(segNum2, 1); // if its a add type update add
                else updateSegtree2(segNum2, -1); // else erase the value

                // cout << "Check " << starting -1 << " "<< x << " and " << updatenumber << " " << x2 << endl;
                // for(int i = 0; i < MN*2;i++) if(segtree2[i] != 0) {cout << "segtree2[" << i << "] " << segtree2[i] << endl;}

                // cout << "Looking at " << segtree2[1] << endl;
                if (!updates2.empty()){
                    if (updates2.top().x != x) {
                        if(segtree2[1] > ans) {
                            // cout << x << " " << segNum << " and " << x2 << " " << segNum2 << endl;
                            // for(int i = 0; i < MN*2;i++) if(segtree[i] != 0) {cout << "segtree[" << i << "] " << segtree[i] << endl;}
                            ans = segtree2[1];
                        }
                    }
                }
                else if(segtree2[1] > ans) ans = segtree2[1];
                // if(segtree2[1] > ans) ans = segtree2[1];
                updatenumber++;
                // cout << "tpi " << segtree2[1] << endl;
            }

            starting++;
        }

        // for(int i = 0; i < MN*2;i++) if(segtree[i] != 0) {cout << "segtree[" << i << "] " << segtree[i]  << " lined " << lined<< endl;}

        cout << "Case " << t+1 << ": " << ans << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)

*/
/*
1
4
1 5
1 6
1 7
8 10




4
5
2 3
1 3
1 5
3 4
4 5
5
1 2
1 3
2 3
1 4
1 5
4
1 5
1 6
1 7
8 10
3
1 2
3 4
5 6

*/







// #include <bits/stdc++.h>
// #define ll long long
// #define int long long
// #define endl "\n"
// #define pb(x) push_back(x)
// #define mp(x, y) make_pair(x, y)
// using namespace std;
// const int INF = 0x3f3f3f3f;
// const ll INFL = 0x3f3f3f3f3f3f3f3f;
// const int MN = 1e4 + 5; // needs 1e5

// // int segmentPoints[MN][2];
// set<int> segments[MN]; // what is the set of segements if I draw a line at i
// vector<int> cordCompress;
// set<int> preCordCompress; // of course it needs cordinate compression

// bool arc[MN][MN]; // holds which segments are touched are true
// // At [i][j] where i is the x value and j is the segmentNum true means that it can be touched.
// bool updated[MN]; // holds which things have been updated or not


// struct update {
//     int x; // what x value the update happens at
//     int segNum; // which segment it is (useful for sets)
//     int upType; // update type (1 for remove, 0 for add)
// };

// // I don't think I know enough c++ to write this during the ccc or something where I can't use my old code/ the internet
// struct CompareXValues { // Why is the & after const ???
//     bool operator()(update const& update1, update const& update2) {return update1.x > update2.x;}
// };


// int32_t main() {
//     cin.sync_with_stdio(0); cin.tie(0);
//     int T;
//     cin >> T;
//     // prio queue!
//     priority_queue<struct update, vector<update>, CompareXValues> updates;
//     for (int t = 0; t < T; t++) {
//         //reset
//         for (int i = 0; i < MN; i++) {
//             segments[i].clear();
//             for (int j = 0; j < MN; j++) arc[i][j] = 0;
//             updated[i]=false;
//         }
//         cordCompress.clear();
//         preCordCompress.clear();

//         int N;
//         cin >> N;
//         set<int> curLines = {};
//         for (int i = 1; i <= N; i++) {
//             int a, b;
//             cin >> a >> b;
//             b++;
//             preCordCompress.insert(a);
//             preCordCompress.insert(b);
//             update temp = {a, i, 1};
//             updates.push(temp);
//             temp = {b, i, 0};
//             updates.push(temp);
//         }
//         for (auto i: preCordCompress) cordCompress.pb(i);
//         sort(cordCompress.begin(), cordCompress.end());

//         for (int i: cordCompress) cout << i << endl;

//         int curStep = -1;

//         while (!updates.empty()) {
//             int x = updates.top().x;
//             int segNum = updates.top().segNum;
//             int upType = updates.top().upType;
//             updates.pop();

//             cout << "Update at: " << x << " segment number " << segNum << " Update type: " << upType << endl;
//             auto xVal = lower_bound(cordCompress.begin(), cordCompress.end(), x) - cordCompress.begin();
//             if (upType) arc[xVal][segNum] = true;
//             else arc[xVal][segNum] = false;

//             curStep = x;
//             if (!updates.empty()){
//                 if (updates.top().x == curStep) continue;
//             }
//             // for all of the segments if the last time we check it was true, remain true
//             for (int i = 0; i <= N; i++) {
//                 if(!updated[i] && arc[max(0, (int)(xVal)-1)][i]) {
//                     arc[i][xVal] = true;
//                 }
//             }
//             for (int i = 0; i < MN; i++) updated[i] = false;
//         }
//         int ans = 0;
//         for (int i = 0; i < N+1; i++) {
//             for (int j = i+1; j < N+1; j++) {
//                 int segs = 0; // segments covered
//                 for (int k = 0; k < N; k++) {

//                     if (arc[i][k] || arc[j][k]) segs++;
//                 }

//                 cout << "With lines at " << cordCompress[i] << " and  " << cordCompress[j] << " Touches " << segs << " segments " << endl;
//                 ans = max(segs,ans);
//             }
//         }
//         for (int i = 0; i <= N; i++){
//             for (int j = 0; j <= N; j++){
//                 cout << arc[i][j] << " ";
//             }
//             cout << endl;
//         }

//         cout << "Case " << t+1 << ": " << ans << endl;
//     }
//     return 0;
// }
// // You need to just AC more (this is now free motivation)

// /*
// 4
// 5
// 2 3
// 1 3
// 1 5
// 3 4
// 4 5
// 5
// 1 2
// 1 3
// 2 3
// 1 4
// 1 5
// 4
// 1 5
// 1 6
// 1 7
// 8 10
// 3
// 1 2
// 3 4
// 5 6

// */