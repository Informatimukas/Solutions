#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t, sx, sy, ex, ey;
    cin >> t >> sx >> sy >> ex >> ey;
    string s;
    cin >> s;
    for (int i = 0; i < t; i++) {
        if (s[i] == 'E' && sx < ex)
            ++sx;
        else if (s[i] == 'S' && sy > ey)
            --sy;
        else if (s[i] == 'W' && sx > ex)
            --sx;
        else if (s[i] == 'N' && sy < ey)
            ++sy;
        if (sx == ex && sy == ey) {
            cout << i + 1 << "\n";
            return 0;
        }
    }
    cout << "-1\n";
    return 0;
}
