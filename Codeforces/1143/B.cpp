#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll Digits(ll num) {
    ll res = 1;
    while (num) {
        res *= num % 10;
        num /= 10;
    }
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    ll pw = 1;
    ll res = Digits(n);
    while (pw <= n) {
        res = max(res, Digits((n / pw - 1) * pw + pw - 1));
        pw *= 10;
    }
    cout << res << "\n";
    return 0;
}
