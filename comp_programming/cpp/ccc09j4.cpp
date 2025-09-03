// https://dmoj.ca/problem/ccc09j4
// construction
// WELCOME TO CCC GOOD LUCK TODAY
#include <bits/stdc++.h>
#define ll long long
// #define int long long
#define endl "\n"
using namespace std;

// non inclusive on right side hopefully
const int INF = 0x3f3f3f3f;
const int MN = 0;

// room + place - lastPlace
// "WELCOME.TO.CCC" // 14, 17 room = 3, place = 2, lastplace = 0, spaces = 5 total, 5 / place - lastPlace
// Get remainder, (room + place - lastPlace) % (place - lastPlace)
// for the first remainder places add (room + place - lastPlace) / (place - lastPlace) + 1 spaces
// then for the rest add (room + place - lastPlace) / (place - lastPlace) spaces
string msg[7] = {"WELCOME", "TO", "CCC", "GOOD", "LUCK", "TODAY"};
int lens[7] = {7, 2, 3, 4, 4, 5};

int main() {
    cin.sync_with_stdio(0); cin.tie(0);
    int W; // line length
    cin >> W;
    int lastPlace = 0, place = 0, room = W - 7, largeSpace;
    while (place <= 5) {
        // cout << "STARTING PLACE IS " << place << endl;
        room = W - lens[place];
        // cout <<"Place " << place << " subtracted " << lens[place] << " space left " << room << endl;
        place++;
        bool switch_blade = false;
        while(lens[place] + 1 <= room) { // get max words that can fit on the line
            room -= (lens[place] + 1); // 1 + space
            // cout <<"Place " << place << " subtracted " << lens[place] << " space left " << room << endl;
            place++;
            switch_blade = true;
            if (place >= 6) break;

        }
        // cout << "What " << (place - lastPlace - 1) << " and " << place << " and "<<  lastPlace << endl;
        cout << msg[lastPlace];
        int numWords = place - lastPlace - 1;
        int spacesTot = room + numWords;
        string spaces = "";
        if (!(place == lastPlace) && numWords) {
            for (int i = 0; i < spacesTot / numWords; i++) spaces.append(".");
        }
        else spaces.append("End"); // why always end?
        if(!(place == lastPlace) && numWords) largeSpace = spacesTot % numWords;
        else largeSpace = -1;

        // cout << "Place " << place << " Last " << lastPlace << " Spaces " << spacesTot << " spaces " << spaces << " room " << room << " large " << largeSpace << endl;

        for (int i = lastPlace + 1; i < place; i++) {
            if(largeSpace) {
                cout << ".";
                largeSpace--;
            }
            cout << spaces << msg[i];
        }
        if (place != 7 && place - lastPlace == 1) {
            for (int i = 0; i < room; i++ ) cout << ".";
        }
        cout << endl;
        lastPlace = place;
        // if(!switch_blade) place++;
    }


    return 0;
}
// You need to just AC more (this is now free motivation)