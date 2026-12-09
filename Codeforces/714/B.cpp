#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a)
        cin >> x;
    ranges::sort(a);
    if (a[0] == a.back()) {
        cout << "YES\n";
        return 0;
    }
    int x = (a.back() + a[0]) % 2 ? a[0] : (a.back() + a[0]) / 2;
    for (auto num : a)
        if (num != a[0] && num != a.back() && num != x) {
            cout << "NO\n";
            return 0;
        }
    cout << "YES\n";
    return 0;
}
