// https://dmoj.ca/problem/dmopc23c1p3


// Keep quering forwards until, the number of different elements doesn't change
// Then binary search backwards to find where the similar element to i where i is less than
// similar element, are the same
// This can be found by ???


#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 5000+5;

int arr[MN]; // 1 indexed
int diff[MN];
int pos[MN]; // lastest pos


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, different = 1;
    cin >> N;
    arr[1] = different;
    diff[1] = 1; // not used
    pos[1] = 1;
    int last = 1; // Last query reponse
    for(int i = 2; i <= N; i++) {
        cout << "? " << 1 << " " << i << endl << flush;
        int newest;
        cin >> newest; // The current query answer
        // cout << "new " << newest << " old " << last << endl;
        if(newest != last) { // It's a different element
            different++;
            arr[i] = different;
            diff[i] = diff[i - 1] + 1;
            pos[different] = i;
            last = newest;

            continue;
        }
        // Not effiecent
        vector<pair<int, int>> toCheck;
        toCheck.clear();
        for(int j = 1; j <= different; j++) toCheck.push_back({pos[j], j});
        sort(toCheck.begin(), toCheck.end());

        // for(int j = 0; j < toCheck.size(); j++) {
        //     cout << "CHECKING " << toCheck[j].first << " " << toCheck[j].second << endl;
        // }

        int low = 0, high = toCheck.size() - 1;
        int mid = (low+high)/2;
        // cout << "high " << high << "low " << low << endl;
        // for(int j = 1; j <= N; j++) cout << "pos[" << j << "] " << pos[j] << endl;
        while(low <= high) {
            // cout << "high " << high << "low " << low << "m id " << mid << endl;
            int response, response2;
            cout << "? " <<  toCheck[mid].first << " " << i << endl << flush;
            cin >> response;

            cout << "? " << toCheck[mid].first << " " << i - 1 << endl << flush;
            cin >> response2;

            if(response == response2) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
            // cout << "1high " << high << "low " << low << "m id " << mid << endl;
            mid = (low+high)/2;
            // cout << "2high " << high << "low " << low << "m id " << mid << endl;
        }
        // cout << "toCheck[mid].second " << toCheck[mid].second << " mi d " << mid << endl;
        arr[i] = toCheck[mid].second;
        pos[arr[i]] = i;

    }

    cout << "! ";
    for(int i = 1; i <= N; i++) {
        cout << arr[i];
        if(i != N) cout << " ";
    }
    cout << endl;

    return 0;
}
// You need to just AC more (this is now free motivation)

/*
7
1 2 2 3 2 2 1
1 2 3 4 5 6 7

6
1 2 3 1 2 3
1 2 3 4 5 6
*/