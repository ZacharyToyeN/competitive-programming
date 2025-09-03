// Time to face my fear - slight amounts of geometry
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int N = -1;
    while(N) {
        int tot = 0;
        cin >> N;
        for(double i = -N; i <= N; i++)tot += floor(sqrt((double)N*N - (double)i*i))*2 + 1;
        if(N) cout << tot << endl;
    }
    return 0;
}
// You need to just AC more
