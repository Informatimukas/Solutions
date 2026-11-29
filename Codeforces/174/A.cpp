#include <bits/stdc++.h>
using namespace std;

using ld = long double;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, b;
    cin >> n >> b;
    ld cur = b;
    vector<int> a(n);
    for (auto& x : a) {
        cin >> x;
        cur += x;
    }
    cur /= n;
    for (auto x : a)
        if (cur < x) {
            cout << "-1\n";
            return 0;
        }
    for (auto x : a)
        cout << fixed << setprecision(6) << cur - x + 1e-7 << "\n";
    return 0;
}
