#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr ll mod = 998244353;
constexpr int Maxn = 2000005;

vector<ll> fac(Maxn);
vector<ll> ifac(Maxn);

ll toPower(ll a, ll p) {
    ll res = 1;
    while (p) {
        if (p & 1)
            res = res * a % mod;
        p >>= 1;
        a = a * a % mod;
    }
    return res;
}

ll Inv(ll x) { return toPower(x, mod - 2); }

ll C(int n, int k) {
    if (n < 0 || k < 0 || k > n)
        return 0;
    return fac[n] * ifac[k] % mod * ifac[n - k] % mod;
}

ll CWithReps(int n, int k) {
    if (k == 0)
        return n == 0 ? 1 : 0;
    return C(n + k - 1, k - 1);
}

ll Solve(const vector<int>& a, int m) {
    int k = 0;
    for (auto x : a)
        if (x == -1)
            ++k;
        else {
            m -= x;
            if (m < 0)
                return 0;
        }
    ll sq = 0, empty1 = 0, empty2 = 0, empty12 = 0, res = 0;
    ll empty = 0, sum = 0;
    ll n = a.size();
    for (int i = 0; i < n; i++)
        if (a[i] == -1) {
            empty12 = (empty12 + empty * 2 % mod * (n - i)) % mod;
            empty2 = (empty2 + sum * 2 % mod * (n - i)) % mod;
            sq = (sq + (n - i)) % mod;
            ++empty;
        } else {
            empty1 = (empty1 + empty * 2 % mod * a[i] % mod * (n - i)) % mod;
            res = (res + sum * 2 % mod * a[i] % mod * (n - i)) % mod;
            res = (res + static_cast<ll>(a[i]) * a[i] % mod * (n - i)) % mod;
            sum = (sum + a[i]) % mod;
        }
    res = res * CWithReps(m, k) % mod;
    res = (res + (empty1 + empty2) * C(m + k - 1, k)) % mod;
    res = (res + empty12 * C(m + k - 1, k + 1)) % mod;
    ll mult = (2ll * C(m + k, k + 1) - C(m + k - 1, k) + mod) % mod;
    res = (res + sq * mult) % mod;
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    fac[0] = ifac[0] = 1;
    for (int i = 1; i < Maxn; i++) {
        fac[i] = i * fac[i - 1] % mod;
        ifac[i] = Inv(fac[i]);
    }
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<int> tmp(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> tmp[i];
        int op, l, r, m;
        cin >> op >> l >> r >> m;
        vector<int> a;
        for (int i = l; i <= r; i++)
            a.push_back(tmp[i]);
        cout << Solve(a, m) << "\n";
    }
    return 0;
}
