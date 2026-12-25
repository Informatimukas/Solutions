#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll Sum(ll k) { return k * (k - 1) / 2; }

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
        vector mn(n + 1, -1);
        vector delt(n + 2, 0ll);
        vector dcnt(n + 2, 0);
        for (int i = n - 1; i >= 0; i--) {
            int rind = n - 1 - i;
            delt[1] += rind;
            delt[a[i] + 1] -= rind;
            dcnt[1]++;
            dcnt[a[i] + 1]--;
            if (mn[a[i]] == -1)
                mn[a[i]] = rind;
        }
        ll sum = 0, mx = 0;
        ll tsum = 0, tcnt = 0;
        for (int i = 1; i <= n; i++) {
            tsum += delt[i];
            tcnt += dcnt[i];
            if (tcnt == 0)
                break;
            ll my = tsum - Sum(tcnt);
            sum += my;
            if (mn[i] != -1)
                mx = max(mx, tsum - mn[i] - Sum(tcnt - 1) - my);
        }
        sum += mx;
        cout << sum << "\n";
    }
    return 0;
}
