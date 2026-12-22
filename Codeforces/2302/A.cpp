#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        string s;
        cin >> s;
        int l = 0;
        vector<int> L(n);
        for (int i = 0; i < n; i++) {
            L[i] = l;
            l += s[i] == 'o';
        }
        int r = 0;
        vector<int> R(n);
        for (int i = n - 1; i >= 0; i--) {
            R[i] = r;
            r += s[i] == 'l';
        }
        int res = 0;
        for (int i = 1; i + 1 < n; i++) {
            int nd = s[i] != 'w';
            if (R[i] == 0)
                ++nd;
            int has = L[i];
            if (has == 0) {
                ++has;
                ++nd;
            }
            if (k >= nd)
                res = max(res, 2 + has + min(i - has, k - nd));
        }
        cout << res << "\n";
    }
    return 0;
}
