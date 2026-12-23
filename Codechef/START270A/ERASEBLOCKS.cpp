#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        array<int, 3> dp{};
        ll res = 0;
        for (int i = 0; i < s.length(); i++) {
            if (i && s[i] != s[i - 1]) {
                int lst = dp[2];
                dp[2] = dp[1];
                dp[1] = dp[0];
                dp[0] = lst;
            }
            ++dp[1];
            res += dp[0] + dp[1];
        }
        cout << res << "\n";
    }
    return 0;
}
