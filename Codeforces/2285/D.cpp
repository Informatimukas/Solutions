#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr int Maxn = 200005;
constexpr ll mod = 1000000007;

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

ll Inv(ll a) { return toPower(a, mod - 2); }

ll C(int n, int k) {
    if (n < 0 || k < 0 || k > n)
        return 0;
    return fac[n] * ifac[k] % mod * ifac[n - k] % mod;
}

int Count(map<ll, vector<int>>& M, ll v, int lef, int rig) {
    if (lef > rig)
        return 0;
    auto it = M.find(v);
    if (it == M.end())
        return 0;
    auto& V = it->second;
    return ranges::upper_bound(V, rig) - ranges::lower_bound(V, lef);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    fac[0] = ifac[0] = 1;
    for (int i = 1; i < Maxn; i++) {
        fac[i] = static_cast<ll>(i) * fac[i - 1] % mod;
        ifac[i] = Inv(fac[i]);
    }
    int T;
    cin >> T;
    while (T--) {
        int n, m, q;
        cin >> n >> m >> q;
        vector<int> a(n);
        for (auto& x : a)
            cin >> x;
        map<ll, vector<int>> M;
        ll cur = 0;
        for (int i = 0; i < n; i++) {
            cur += a[i] - a[n - 1 - i];
            M[cur].push_back(i);
        }
        while (q--) {
            int ind, v;
            cin >> ind >> v;
            --ind;
            vector un = {n, 0, ind, n - 1 - ind};
            ranges::sort(un);
            un.erase(ranges::unique(un).begin(), un.end());
            int cnt = 0;
            for (int i = 0; i + 1 < un.size(); i++) {
                int l = un[i], r = un[i + 1];
                int nd = 0;
                if (un[i] >= n - 1 - ind)
                    nd += v;
                if (un[i] >= ind)
                    nd -= v;
                cnt += Count(M, nd, l, r - 1);
            }
            cout << C(cnt - 1, m - 1) << "\n";
        }
    }
    return 0;
}
