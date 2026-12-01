#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a)
        cin >> x;
    ranges::sort(a);
    ll res = 0;
    for (int i = 0; i < n; i++)
        res += abs(a[i] - (i + 1));
    cout << res << "\n";
    return 0;
}
