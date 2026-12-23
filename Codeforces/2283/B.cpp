#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (auto& x : a)
            cin >> x;
        int res = n;
        for (auto x : a) {
            int cnt = 0;
            for (auto y : a)
                cnt += y % x == 0;
            res = min(res, n - cnt);
        }
        cout << res << "\n";
    }
    return 0;
}
