// https://open.kattis.com/contests/cxybgo/problems/roberthood

#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
#define pb(x) push_back(x)
#define mp(x, y) make_pair(x, y)
using namespace std;

using vi = vector<int>;
using pii = pair<int, int>;
#define rep(i, a, b) for(int i = (a); i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()

const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;
const int MOVES[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
const int MN = 0;
const int MOD = 1e9 + 7;

template <class T> int sgn(T x) { return (x > 0) - (x < 0); }
template <class T> struct Point {
using P = Point;
T x, y;
explicit Point(T x = 0, T y = 0) : x(x), y(y) {}
auto operator<=>(const P&) const = default;
P operator+(const P& p) const { return P(x + p.x, y + p.y); }
P operator-(const P& p) const { return P(x - p.x, y - p.y); }
P operator*(T d) const { return P(x * d, y * d); }
P operator/(T d) const { return P(x / d, y / d); }
T dot(const P& p) const { return x * p.x + y * p.y; }
T cross(const P& p) const { return x * p.y - y * p.x; }
T cross(const P& a, const P& b) const { return (a - *this).
cross(b - *this); }
T dist2() const { return x * x + y * y; }
long double dist() const { return sqrt((long double)dist2());
}
// angle to x−axis in interva l [−pi , pi ]
long double angle() const { return atan2(y, x); }
P unit() const { return *this / dist(); } // makes d is t ()=1
P perp() const { return P(-y, x); } // rotates +90degrees
P normal() const { return perp().unit(); }
// returns point rotated 'a ' radians ccw around the origin
P rotate(long double a) const {
return P(x * cos(a) - y * sin(a), x * sin(a) + y * cos(a));
}
friend ostream &operator<<(ostream &os, const P& p) {
return os << '(' << p.x << ',' << p.y << ')';
}
};


typedef Point<ll> P;
vector<P> convexHull(vector<P> pts) {
    if (sz(pts) <= 1) return pts;
    sort(all(pts));
    vector<P> h(sz(pts)+1);
    int s = 0, t = 0;
    for (int it = 2; it--; s = --t, reverse(all(pts)))
    for (P p : pts) {
        while (t >= s + 2 && h[t-2].cross(h[t-1], p) <= 0) t--;
        h[t++] = p;
    }
    return {h.begin(), h.begin() + t - (t == 2 && h[0] == h[1])};
}

typedef Point<ll> P;
array<P, 2> hullDiameter(vector<P> S) {
    int n = sz(S), j = n < 2 ? 0 : 1;
    pair<ll, array<P, 2>> res({0, {S[0], S[0]}});
    rep(i,0,j)
    for (;; j = (j + 1) % n) {
        res = max(res, {(S[i] - S[j]).dist2(), {S[i], S[j]}});
        if ((S[(j + 1) % n] - S[j]).cross(S[i + 1] - S[i]) >= 0)
        break;
    }
    return res.second;
}

int main() {
    int n;
    vector<P> pl;
    cin >> n;
    for (int i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;
        pl.push_back((P){a, b});
    }
    vector<P> ch = convexHull(pl);
    auto [a, b] = hullDiameter(ch);
    cout << fixed << sqrt((a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y)) << endl;
    return 0;
}