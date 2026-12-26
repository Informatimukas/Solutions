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
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        if (k == 1) {
            cout << "-1\n";
            continue;
        }
        int lst = n + 1 - k;
        int mx = 1, mn = lst + 1;
        for (int i = 2; i <= lst; i++)
            if (a[i] > a[mx])
                mx = i;
        for (int i = lst + 1; i <= n; i++)
            if (a[i] < a[mn])
                mn = i;
        if (a[mx] > a[mn])
            cout << mx << " " << mn << "\n";
        else cout << "-1\n";
    }
    return 0;
}
