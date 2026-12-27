#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr ll Inf = 9e18l;

struct UnionSet {
    vector<int> par, siz;
    UnionSet(int n): par(n + 1), siz(n + 1, 1) {
        iota(par.begin(), par.end(), 0);
    }
    int getPar(int x) { return par[x] == x ? x : par[x] = getPar(par[x]); }
    bool unionSet(int a, int b) {
        a = getPar(a), b = getPar(b);
        if (a == b)
            return false;
        if (siz[a] < siz[b])
            swap(a, b);
        siz[a] += siz[b];
        par[b] = a;
        return true;
    }
};

ll Count(ll siz) { return (1 + siz) * siz / 2; }

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m, q;
        cin >> n >> m >> q;
        vector<array<int, 3>> E(m);
        for (auto& a : E)
            for (auto& v : a)
                cin >> v;
        ranges::sort(E, {}, [](auto&& x) { return x[2]; });
        UnionSet U(n);
        vector<int> seq;
        vector<ll> sum = {0};
        ll earn = 0;
        for (auto& a : E)
            if (U.unionSet(a[0], a[1])) {
                auto nsum = sum.back() + a[2];
                seq.push_back(a[2]);
                sum.push_back(nsum);
            } else earn += a[2];
        while (q--) {
            ll x;
            cin >> x;
            int lef = 0, rig = seq.size();
            ll ans = -Inf;
            while (lef <= rig) {
                int mid = (lef + rig) / 2;
                ll cand = sum.back() - sum[mid] + earn - Count(n - 1 - mid) * x;
                ans = max(ans, cand);
                ll nxtCand = mid == seq.size() ? -Inf :
                    sum.back() - sum[mid + 1] + earn - Count(n - 1 - (mid + 1)) * x;
                if (nxtCand >= cand)
                    lef = mid + 1;
                else rig = mid - 1;
            }
            cout << ans << (q ? ' ' : '\n');
        }
    }
    return 0;
}
