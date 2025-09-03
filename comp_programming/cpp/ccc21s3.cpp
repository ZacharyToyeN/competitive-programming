// https://dmoj.ca/problem/ccc21s3
// template-less

// So it's possible to solve this with binary search apparently
// So if the idx is less than the idx-1 and idx+1 then it is atleast a local minimum
// problem is that not sure if there are multiple minimums

// best is between the lowest person and the highest person because otherwise you move every person in the same direction which is suboptimal
// but this can probably be extend to the lowest person + hearing dist?

// I guess we just pray that we hit the global minima. . . .
#include <iostream>
#include <algorithm>

typedef long long ll; // 1e9 * 1e4 max ????
using namespace std;
const ll MN = 2e5 + 2; 
const int INF = 0x3f3f3f3f;

struct person {
    ll position; // init position on the field
    ll speed; // max sped
    ll dist; // hearing dist
};

bool custcomp(person p1, person p2) {
    return p1.position < p2.position;
};


ll N;
person ppl[MN];

ll totTime(ll idx) {
    ll tot = 0;
    for(ll i = 0; i < N; i++) {
        if(abs(ppl[i].position-idx)>ppl[i].dist) tot += (abs(ppl[i].position-idx)-ppl[i].dist) * ppl[i].speed;
        // cout << "l: " << tot  << " " <<ppl[i].position - idx<< " - "<< ppl[i].dist << " * " << ppl[i].speed << endl;
        // cout << ppl[i].position <<" - " <<idx <<" = " << ppl[i].position - idx  <<endl;
    }

    return tot;
}
// 0 good, -1 left, 1 right
ll time (ll idx) {
    ll l = totTime(idx-1), r = totTime(idx+1), mid = totTime(idx);
    // ll l = 0, r = 0, mid = 0;
    // for(ll i = 0; i < N; i++) {
    //     if(abs(ppl[i].position-idx-1)>ppl[i].dist) l += (abs(ppl[i].position-idx-1)-ppl[i].dist) * ppl[i].speed;
    //     if(abs(ppl[i].position-idx)>ppl[i].dist) mid += (abs(ppl[i].position-idx)-ppl[i].dist) * ppl[i].speed;
    //     if(abs(ppl[i].position-idx+1)>ppl[i].dist) r += (abs(ppl[i].position-idx+1)-ppl[i].dist) * ppl[i].speed;
    //     // cout << "l " << l << " " <<ppl[i].position - idx-1 << " - "<< ppl[i].dist << " * " << ppl[i].speed << endl;
    //     // cout << ppl[i].position <<" - " <<idx+1 <<" = " << ppl[i].position - idx-1  <<endl;
    //     // cout << "r "  << r << endl;
    //     // cout << "mid " << mid << endl;
    // }
    // cout << totTime(idx-1);
    // cout << "At " << idx << " l: " << l << " mid: " << mid << " r: " << r << endl;
    if(l > mid && mid > r) return 1;
    if(l < mid && mid < r) return -1;
    return 0;
}



int32_t main() {
    cin.sync_with_stdio(0);
    cin.tie(0);

    cin >> N;
    for(ll i = 0 ; i < N; i++) {
        ll p, w, d;
        cin >> p >> w >> d;
        person temp = {p, w, d};
        ppl[i] = temp;
    }

    sort(ppl, ppl+N, custcomp);

    ll l = ppl[0].position, r = ppl[N-1].position, res = -INF;
    // for(int i = 0; i < N; i++) cout << ppl[i].position << " " << ppl[i].speed << " " << ppl[i].dist << endl;
    ll mid = r/2;
    while(res != 0 && l < r) {
        // cout << "Mid " << mid << endl;
        res = time(mid);
        if(res == 1) l = mid;
        if(res == -1) r = mid;
        if(res != 0) mid = (l+r)/2;

    }
    // cout << mid << endl;

    cout << totTime(mid) << endl;



    return 0;
}