// https://dmoj.ca/problem/ccc21s4
// Only use walkways to get to school from a station
// or a set of connecting walkways to get to school
// otherwise no point in using them because there is 1 fixed speed train.

// starts at station 0, ends at stations N-1
#include <bits/stdc++.h>

using namespace std;
const int MN = 2e5 + 5;
const int INF = 0x3f3f3f3f;

vector<int> walkways[MN], reversedWalk[MN];
int stations[MN];
int dist[MN]; // from the ith station you can make it to the end in distance dist.

void pathFind(int a) {
    memset(dist, INF, MN);
    priority_queue<pair<int, int>> pq;
    pq.push({a, 0});
    while(!pq.empty()) {
        auto[node, dis] = pq.top();
        pq.pop();
        for(auto next: reversedWalk[node]) {
            if(dist[next] <= dis+1) continue;
            dist[next] = dis+1;
            pq.push({next, dis+1});
        }
    }
}

int main() {
    int N, W, D;
    cin >> N >> W >> D;
    for(int i = 0; i < W; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        walkways[a].push_back(b);
        reversedWalk[b].push_back(a);
    }
    int trainDist = -1; // the amount of time it would take to only take the train
    for(int i = 0; i < N; i++) {
        int a;
        cin >> a;
        a--;
        stations[i] = a;
        if(a == N-1) trainDist = i;
    }
    pathFind(N-1);

    int bestDist = trainDist; // The current best distance
    int fromStation = -1; // The station it's from if using walkways
    for(int i = 0; i < bestDist; i++) {
        // Take the train to station i, then use walkways to get to station N-1
        // cout << "start " << i << " + " << dist[stations[i]] << " " << stations[i] << endl;
        if(i + dist[stations[i]] < bestDist) {
            bestDist = i + dist[stations[i]];
            fromStation = stations[i];
        }
    }


    // cout << "Distances " << ": ";
    // for(int j = 0; j < N; j++) cout << dist[j] << " ";
    // cout << endl;

    // for(int j = 0; j < N; j++) {
    //     for(auto help: reversedWalk[j]) {
    //         cout << j << " connects to " << help << endl;
    //     }
    // }

    // cout << "Stations on day " << ": ";
    // for(int j = 0; j < N; j++) cout << stations[j] << " ";
    // cout << endl;

    for(int i = 0; i < D; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        int stationA = stations[a];
        int stationB = stations[b];
        if(stationA == N-1) trainDist = b;
        if(stationB == N-1) trainDist = a;
        swap(stations[a], stations[b]);

        // cout << "Stations on day " << i << ": ";
        // for(int j = 0; j < N; j++) cout << stations[j] << " ";
        // cout << endl;

        // cout << fromStation << " or " << N-1 << " is not "<< stationA  << " or " << stationB << endl;
        // The best station changed, or end station got moved
        if(stationA == fromStation || stationB == fromStation || stationA == N-1 || stationB == N-1) {
            bestDist = trainDist;
            // cout << "bestDist " << bestDist << endl;
            for(int j = 0; j < trainDist; j++) {
                // cout << j << " + " << dist[stations[j]] << endl;
                if(j + dist[stations[j]] < bestDist) {
                    bestDist = j + dist[stations[j]];
                    fromStation = stations[j];
                }
            }
        }
        else { // otherwise check using station A or B
            // cout << "bestDist " << bestDist << endl;
            // cout << a << " + " << dist[stationA] << endl;
            if(a + dist[stationA] < bestDist) {
                bestDist = a + dist[stationA];
                fromStation = stationA;
            }
            // cout << b << " + "<<dist[stationB] << endl;
            if(b + dist[stationB] < bestDist) {
                bestDist = a + dist[stationB];
                fromStation = stationB;
            }
            // cout << "bestDist " << bestDist << endl;
        }
        cout << bestDist << endl;
    }

    return 0;
}
// You need to just AC more

/*
4 3 3
1 2
3 4
4 1
1 4 3 2
3 4
4 2
3 2
*/