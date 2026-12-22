#include <bits/stdc++.h>
using namespace std;

constexpr int Inf = 1000000000;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            int x, h;
            cin >> x >> h;
            a[i] = x + h;
        }
        if (a[0] + 1 >= a[n - 1]) {
            cout << max(0, a[n - 1] - a[0]) << "\n";
            continue;
        }
        map<int, int> M;
        M[a[n - 1]] = Inf;
        for (int i = n - 2; i > 0; i--)
            if (a[0] < a[i] && a[i] < a[n - 1])
                M[a[i]] = min(M[a[i]] + 1, M[a[i] + 1]);
        cout << (M[a[0] + 1] <= k ? -1 : a[n - 1] - a[0]) << "\n";
    }
    return 0;
}
