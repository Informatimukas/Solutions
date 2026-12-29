#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, k, m;
        cin >> n >> k >> m;
        vector has(n + 1, false);
        for (int i = 0; i < m; i++) {
            int a;
            cin >> a;
            has[a] = true;
        }
        if ((n - m) % (k - 1)) {
            cout << "NO\n";
            continue;
        }
        int sid = (k - 1) / 2;
        vector<int> rem;
        for (int i = 1; i <= n; i++)
            if (!has[i])
                rem.push_back(i);
        int L = rem[sid - 1], R = rem[rem.size() - sid];
        bool ok = false;
        for (int i = L; i <= R; i++)
            if (has[i]) {
                ok = true;
                break;
            }
        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
