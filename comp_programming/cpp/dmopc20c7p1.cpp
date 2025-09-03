// https://dmoj.ca/problem/dmopc20c7p1

#include <iostream>
#include <map>

using namespace std;
const int MN = 5e5;

map<int, int> m;


int main () {
    cin.sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;
    for(int i = 0; i < N*2; i++) {
        int a;
        cin >> a;
        if(m.contains(a)) {
            m[a]++;
        }
        else {
            m[a] = 1;
        }
    }
    int highest = 0;
    for(auto[key, val]: m) {
        highest = max(val, highest);
    }
    cout << min(highest, N);

    return 0;
}