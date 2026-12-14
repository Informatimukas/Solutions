#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (auto& x : a)
            cin >> x;
        int lef = 0, rig = n - 1;
        ll res = 0;
        for (int i = 0; i < k - 1 && lef < rig && lef <= n - k; i++, lef++, rig--)
            res += max(a[lef], a[rig]);
        while (lef <= rig) {
            if (lef <= n - k || lef >= k - 1)
                res += a[lef];
            ++lef;
        }
        cout << res << "\n";
    }
    return 0;
}
