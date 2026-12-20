#include <bits/stdc++.h>
using namespace std;
#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

struct Tree {
    typedef int T;
    static constexpr T unit = INT_MIN;
    T f(T a, T b) { return max(a, b); } // (any associative fn)
    vector<T> s; int n;
    Tree(int n = 0, T def = unit) : s(2*n, def), n(n) {}
    void update(int pos, T val) {
        for (s[pos += n] = val; pos /= 2;)
        s[pos] = f(s[pos * 2], s[pos * 2 + 1]);
    }
    T query(int b, int e) { // query [ b , e)
        T ra = unit, rb = unit;
        for (b += n, e += n; b < e; b /= 2, e /= 2) {
            if (b % 2) ra = f(ra, s[b++]);
            if (e % 2) rb = f(s[--e], rb);
        }
        return f(ra, rb);
    }
};

int cur[200004];
int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);
    int n, q;
    cin >> n >> q;
    int v1,v2,v3,v4,v5,v6;
    cin >> v1 >> v2 >> v3 >> v4 >> v5 >> v6;
    Tree s1(200000),s2(200000),s3(200000),s4(200000),s5(200000),s6(200000);
    for(int i = 0; i < n; i++) {
        char s;
        cin >> s;
        int rs = s-'0';
        if(rs==1) s1.update(i, s1.query(i,i+1)+1);
        if(rs==2) s2.update(i, s2.query(i,i+1)+1);
        if(rs==3) s3.update(i, s3.query(i,i+1)+1);
        if(rs==4) s4.update(i, s4.query(i,i+1)+1);
        if(rs==5) s5.update(i, s5.query(i,i+1)+1);
        if(rs==6) s6.update(i, s6.query(i,i+1)+1);
        cur[i]=rs;
    }

    for(int i = 0; i < q; i++) {
        int t, a, b;
        cin >> t >> a >> b;
        if(t == 1) {
            if(b==1) s1.update(a, s1.query(a,a+1)+1);
            if(b==2) s2.update(a, s2.query(a,a+1)+1);
            if(b==3) s3.update(a, s3.query(a,a+1)+1);
            if(b==4) s4.update(a, s4.query(a,a+1)+1);
            if(b==5) s5.update(a, s5.query(a,a+1)+1);
            if(b==6) s6.update(a, s6.query(a,a+1)+1);
            if(cur[a]==1) s1.update(a, s1.query(a,a+1)-1);
            if(cur[a]==2) s2.update(a, s2.query(a,a+1)-1);
            if(cur[a]==3) s3.update(a, s3.query(a,a+1)-1);
            if(cur[a]==4) s4.update(a, s4.query(a,a+1)-1);
            if(cur[a]==5) s5.update(a, s5.query(a,a+1)-1);
            if(cur[a]==6) s6.update(a, s6.query(a,a+1)-1);
            cur[a]=b;
        }
        else if(t == 2) {
            if(a==1) v1=b;
            if(a==2) v2=b;
            if(a==3) v3=b;
            if(a==4) v4=b;
            if(a==5) v5=b;
            if(a==6) v6=b;
        }
        else {
            cout << s1.query(a, b+1)*v1 + s2.query(a,b+1)*v2+s3.query(a,b+1)*v3+s4.query(a,b+1)*v4+s5.query(a,b+1)*v5+s6.query(a,b+1)*v6 << endl;
        }
    }
}