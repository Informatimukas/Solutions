#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int x, y, z;
        cin >> x >> y >> z;
        string res(x + y + z, '?');
        char ans;
        if (x >= y && x >= z)
            ans = 'P';
        else if (y >= x && y >= z)
            ans = 'R';
        else ans = 'S';
        ranges::fill(res, ans);
        cout << res << "\n";
    }
    return 0;
}
