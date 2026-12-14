#include <bits/stdc++.h>
using namespace std;

int main() {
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
        if (ranges::count(a, 1) == n)
            cout << "-1\n";
        else if (count(a.begin(), a.begin() + n - 1, 1) == n - 1)
            cout << a.back() << "\n";
        else if (count(a.begin() + 1, a.end(), 1) == n - 1)
            cout << a[0] << "\n";
        else if (count(a.begin() + 1, a.end() - 1, 1) == n - 2)
            cout << a[0] + a.back() - 1 << "\n";
        else cout << accumulate(a.begin(), a.end(), 0) - 1 << '\n';
    }
    return 0;
}
