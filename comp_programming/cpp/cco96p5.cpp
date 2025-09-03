// https://dmoj.ca/problem/cco96p5

// bfs + map
// bfs from a to rome + rome to b [nvm]
// why can't I ac 7p . . . try harder. . . 

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MN = 26 + 4;

unordered_map<string, int> ntn; // name to number
unordered_map<string, int> back; // number to name
vector<string> adj[MN];
bool vis[MN];
string clist[MN]; // cities travelled through

string bfs(string start, string endc) {
    for(int i = 0; i < MN; i++) {
        vis[i] = false;
        clist[i] = "";
    }
    vis[ntn[start]] = true;
    clist[ntn[start]] = start[0];
    queue<string> qu;
    qu.push(start);
    while(!qu.empty()) {
        string city = qu.front();
        int node = ntn[city];
        qu.pop();
        for(string ncity: adj[node]) {
            if(vis[ntn[ncity]]) continue;
            vis[ntn[ncity]] = true;
            clist[ntn[ncity]] = clist[node] + ncity[0];
            qu.push(ncity);
        }
    }
    return clist[ntn[endc]];
}


int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int N, Q;
    cin >> N >> Q;
    int num = 0;
    for (int i = 0; i < N; i++) {
        string a, b;
        cin >> a >> b;
        if(ntn.count(a) == 0) {ntn[a] = num; num++;}
        if(ntn.count(b) == 0) {ntn[b] = num; num++;}
        adj[ntn[a]].pb(b);
        adj[ntn[b]].pb(a);
    }

    for(int i = 0; i < Q; i++) {
        string a, b, ans;
        cin >> a >> b;
        ans = bfs(a,b);
        // ans += bfs(a, "Rome");
        // ans = ans.erase(ans.size() - 1);
        // ans += bfs("Rome", b);
        cout << ans << endl;
    }
    return 0;
}
// You need to just AC more (this is now free motivation)

