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
        int n, m;
        cin >> n >> m;
        vector<int> a(n);
        for (auto& x : a)
            cin >> x;
        int from = 0;
        ll sum = 0;
        vector<int> b(m);
        for (auto& x : b)
            cin >> x;
        ranges::sort(b);
        for (auto x : b) {
            ll cur = 0;
            while (from < x)
                cur += a[from++];
            sum += abs(cur);
        }
        while (from < n)
            sum += a[from++];
        cout << sum << "\n";
    }
    return 0;
}
