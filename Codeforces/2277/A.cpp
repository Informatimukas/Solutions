#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> cnt(n + 1);
        for (int i = 0; i < n; i++) {
            int a;
            cin >> a;
            ++cnt[a];
        }
        int res = 0, has = 0;
        while (res <= n) {
            has += cnt[res];
            if (cnt[res] == 0 || has < k)
                break;
            has -= k;
            ++res;
        }
        cout << res << "\n";
    }
    return 0;
}
