#include <bits/stdc++.h>
using namespace std;

using ll = long long;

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
        ranges::sort(a, greater());
        ll res1 = 0, res2 = 0;
        for (auto x : a) {
            if (res1 > res2)
                swap(res1, res2);
            res1 += 1 << x;
        }
        cout << res1 * res2 << "\n";
    }
    return 0;
}
