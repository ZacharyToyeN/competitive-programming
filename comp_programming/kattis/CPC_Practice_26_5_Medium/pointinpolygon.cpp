// https://open.kattis.com/contests/cxybgo/problems/pointinpolygon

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
    long double dist() const { return sqrt((long double)dist2());}
    // angle to x−axis in interva l [−pi , pi ]
    long double angle() const { return atan2(y, x); }
    P unit() const { return *this / dist(); } // makes d is t ()=1
    P perp() const { return P(-y, x); } // rotates +90 degrees
    P normal() const { return perp().unit(); }
    // returns point rotated 'a' radians ccw around the origin
    P rotate(long double a) const {return P(x * cos(a) - y * sin(a), x * sin(a) + y * cos(a));}
    friend ostream &operator<<(ostream &os, const P& p) {
        return os << '(' << p.x << ',' << p.y << ')';
    }
};

template<class P> bool onSegment(P s, P e, P p) {
    return p.cross(s, e) == 0 && (s - p).dot(e - p) <= 0;
}

typedef Point<double> P;
double segDist(P s, P e, P p) {
    if (s==e) return (p-s).dist();
    auto d = (e-s).dist2(), t = min(d,max(.0,(p-s).dot(e-s)));
    return ((p-s)*d-(e-s)*t).dist()/d;
}

template<class P>
bool inPolygon(vector<P> &p, P a, bool strict = true) {
    int cnt = 0, n = sz(p);
    rep(i,0,n) {
        P q = p[(i + 1) % n];
        if (onSegment(p[i], q, a)) return !strict;
        //or : if (segDist(p [ i ] , q , a) <= eps) return ! s t r i c t ;
        cnt ^= ((a.y<p[i].y) - (a.y<q.y)) * a.cross(p[i], q) > 0;
    }
    return cnt;
}

int main() {
    while (true) {
        int n;
        cin >> n;
        if(n == 0) break;
        vector<P> pl;
        for(int i = 0; i < n; i++) {
            double a, b;
            cin >> a >> b;
            pl.push_back((P){a, b});
        }
        int q;
        cin >> q;
        for(int i = 0; i < q; i++) {
            double a, b ;
            cin >> a >> b;
            if(inPolygon(pl, (P){a,b})) cout << "in" << endl;
            else {
                if(inPolygon(pl, (P){a,b}, false)) cout << "on" << endl;
                else cout << "out" << endl;
            }
        }
    }
    return 0;
}