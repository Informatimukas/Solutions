#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr ll mod = 998244353;

ll Solve(const vector<int>& a) {
    int n = a.size() + 1;
    if (ranges::find(a, n) != ranges::end(a))
        return 0;
    int val = 0, cnt = 0;
    ll res = 1;
    int l = 0, r = a.size() - 1;
    while (a[l] != a[r])
        if (a[l] < a[r]) {
            if (val > a[l])
                return 0;
            if (val == a[l])
                res = res * cnt-- % mod;
            else {
                cnt += a[l] - val - 1;
                val = a[l];
            }
            ++l;
        } else {
            if (val > a[r])
                return 0;
            if (val == a[r])
                res = res * cnt-- % mod;
            else {
                cnt += a[r] - val - 1;
                val = a[r];
            }
            --r;
        }
    if (a[l] != n - 1)
        return 0;
    for (int i = l; i <= r; i++)
        if (a[i] != n - 1)
            return 0;
    if (val < n - 1)
        cnt += n - 2 - val;
    res = 2 * res % mod;
    while (cnt > 0)
        res = res * cnt-- % mod;
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n - 1);
        for (auto& x : a)
            cin >> x;
        cout << Solve(a) << "\n";
    }
    return 0;
}
