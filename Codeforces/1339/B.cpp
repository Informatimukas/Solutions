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
        ranges::sort(a);
        vector<int> res;
        int l = 0, r = a.size() - 1;
        for (int i = 0; i < n; i++)
            if (i % 2 == 0)
                res.push_back(a[l++]);
            else res.push_back(a[r--]);
        for (int i = res.size() - 1; i >= 0; i--)
            cout << res[i] << (i - 1 >= 0 ? ' ' : '\n');
    }
    return 0;
}
