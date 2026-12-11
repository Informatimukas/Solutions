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
        if (ranges::count(a, 0) == 1) {
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
        char cur = 'A';
        for (auto x : a)
            if (x == 0) {
                cout << cur;
                cur = 'B';
            } else cout << 'C';
        cout << "\n";
    }
    return 0;
}
