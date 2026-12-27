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
        vector<int> a(n + 1);
        vector<int> delt(n);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            if (a[i] * i < n)
                delt[a[i] * i]++;
            if ((a[i] + 1) * i < n)
                delt[(a[i] + 1) * i]--;
        }
        int cur = 0;
        vector<int> res;
        for (int i = 0; i < n; i++) {
            cur += delt[i];
            if (cur == 0)
                res.push_back(i);
        }
        cout << res.size() << "\n";
        for (int i = 0; i < res.size(); i++)
            cout << res[i] << (i + 1 < res.size() ? ' ' : '\n');
    }
    return 0;
}
