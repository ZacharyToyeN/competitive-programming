// TMACCs Weekly 2024/09/27, p5
// https://dmoj.ca/problem/2spooky4me

// do I remember my linesweep?
// I'm just gonna use cord compression instead, also stupid use of pq
#include <iostream>
#include <queue>
using namespace std;
const int MN =  2e4 + 2;

int comp[MN], real[MN];

struct compare {
    bool operator()(pair<int, int> a, pair<int, int> b) {
        return a.first > b.first;
    }
};

int main() {
    priority_queue<pair<int, int>, vector<pair<int, int>>, compare> pq;
    int N, L, S;
    cin >> N >> L >> S;
    for(int i = 0; i < N; i++) {
        int a, b, s;
        cin >> a >> b >> s;
        pq.push(make_pair(a, s));
        pq.push(make_pair(b+1, s*-1)); // inclusive on both ends
    }
    comp[0] = 0; // compression
    real[0] = 0;
    int place = 0;
    while(!pq.empty()) {
        auto [l, s] = pq.top();
        pq.pop();
        if(l != comp[place]) {
            place++;
            comp[place] = l;
        }
        real[place] += s;
    }
    if(comp[place] != L) {
        place++;
        comp[place] = L;
    }

    int spok = real[0], t = 0;
    for(int i = 1; i <= place; i++) {
        if(spok < S) t += comp[i] - comp[i-1];
        spok += real[i];
    }

    cout << t << endl;

    return 0;
}
// You need to just AC more
