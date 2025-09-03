#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

#define ll long long
// map(x, y) = (k)sin(a(x - b)) + (k)sin(a(y - b)) + c
// K is it's influence / stretch
// b is shift l/r
// c is shift up down

const int COUNT = 10;
const int aBound = 1000;
const int bBound = 1000;
const int kBound = 1000;
const int cBound = 1000;
const int midX = 50, midY = 50;
const int sizeX = 100, sizeY = 100;

double a[COUNT], b[COUNT], k[COUNT], c[COUNT];
double graph[sizeX][sizeY];

int main() {

    cout << "Starting " << endl;
    srand(time(0));
    for(int i  = 0; i < COUNT; i++) {
        a[i] = rand() % aBound;
        b[i] = rand() % bBound;
        c[i] = rand() % cBound;
        k[i] = rand() % kBound;
    }
    sort(k, k+COUNT);

    for(int x = 0; x < sizeX; x++) {
        for(int y = 0; y < sizeY; y++) {
            for(int i = 0; i < COUNT; i++) {
                graph[x][y] += (k[i] * sin(a[i] * (x - midX - b[i])) + (k[i] * sin(a[i] * (y - midY - b[i])) + c[i])) / (double)COUNT;
                // graph[x][y] += (k[i] * sin(a[i] * (x - midX - b[i])) + (k[i] * sin(a[i] * (y - midY - b[i])) + c[i]));
            }
        }
    }

    for(int i = 35; i < sizeX-30; i++) {
        for(int j = 35; j < sizeY-30; j++) {
            cout << round(graph[i][j]) << " ";
        }
        cout << endl;
    }

    return 0;
}