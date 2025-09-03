// https://dmoj.ca/problem/ccc10s3
// Binary search part 2
// I'm guessing that just like the last problem it's binary search on the solution so
// Last time it was time so I'm guessing this time it's to search for the hose length

// So I need a query for if a certain hose len works or not
// Optimally each fire hydrant should be hose length away from a house
// since there are a max of 1e3 houses and hydrants then I can probably check all possible hydrant placements
// Start at the ith house and place the first hydrant a the ith house's position - hose length (have 2 pointers for what is covered)
// then iterate down the list (and back to the front all the way back to the ith position)
// if a house isn't covered then place a hydrant at house position + hose len

#include <iostream>
#include <algorithm>

using namespace std;
const int MN = (int)1e3 + 3;
const int CIRCLE = (int)1e6;
int H, N; // houses, hydrants
int houses[MN];

int fixNum(int num) {
    if(num < 0) return CIRCLE + num;
    if(num >= CIRCLE) return num - CIRCLE;
    return num;
}

bool checkLen(int hoseLen) {
    int lc, rc; // left covered, right covered
    bool win = false;
    for(int i = 0; i < H; i ++) {
        // check putting the hydrant on the left side
        lc = houses[i] - hoseLen*2;
        rc = houses[i];
        int place = i+1, hydrants = 1;
        if(place == H) place = 0; // circles (I'm failing comp sci cause I don't know geometry)

        while(place != i) {
            if(hydrants > N) break; // over the limit
            if(houses[place] >= lc && houses[place] <= rc) {
                place++;
                if(place >= H) place = 0;
                continue;
            }
            // back around the circle and the house is inside
            if(rc >= CIRCLE && houses[place] <= rc-CIRCLE) {
                place++;
                if(place >= H) place = 0;
                continue;
            }
            if(lc < 0 && houses[place] >= lc+CIRCLE) {
                place++;
                if(place >= H) place = 0;
                continue;
            }
            // cout << "not in" << endl;
            // place it 1 length away from the house which makes it a total of 2 lengths away
            rc = houses[place] + hoseLen * 2;
            hydrants++;
            place++;
            if(place > H) place = 0;
        }
        if(hydrants <= N) return true;


        lc = houses[i];
        rc = houses[i] + 2*hoseLen;
        place = i+1;
        hydrants = 1;
        if(place == H) place = 0; // circles (I'm failing comp sci cause I don't know geometry)

        while(place != i) {
            if(hydrants > N) break; // over the limit
            if(houses[place] >= lc && houses[place] <= rc || rc >= CIRCLE && houses[place] <= rc-CIRCLE || lc < 0 && houses[place] >= lc+CIRCLE) {
                place++;
                if(place >= H) place = 0;
                continue;
            }
            // cout << "no in  " <<endl;
            // place it 1 hoseLen away from the house which makes it a total of 2 lengths away
            rc = houses[place] + hoseLen * 2;
            hydrants++;
            place++;
            if(place >= H) place = 0;

            }
        if(hydrants <= N) return true;
    }
    return false;
}


int main() {
    cin.sync_with_stdio(0);
    cin.tie(0);
    cin >> H;
    for(int i = 0; i < H; i++) cin >> houses[i];
    cin >> N;
    sort(houses, houses+H);
    int low = 0, high = (int)1e6/2;
    int mid = low + (high - low)/2;
    while(low < high) {
        // cout << "mid " << mid << " is " << checkLen(mid) << endl;
        if(checkLen(mid)) high = mid;
        else low = mid+1;
        mid = low + (high-low)/2; // divide the range by 2 and add it to low is the same as the average
    }

    cout << mid << endl;
    return 0;
}