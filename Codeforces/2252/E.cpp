#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr ll mod = 1000000007;

struct pos {
    ll n{};
    int add{}, sub{};
    bool operator<(const pos& oth) const {
        if (n != oth.n)
            return n < oth.n;
        if (add != oth.add)
            return add < oth.add;
        return sub < oth.sub;
    }
};

map<pos, ll> M;

ll Solve(const pos& p) {
    auto it = M.find(p);
    if (it != M.end())
        return it->second;
    if (p.n == 0 && p.add == 0 && p.sub == 0)
        return 1;
    ll res = 0;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2 && i + j + p.add <= p.n; j++) {
            int a = i - j - p.sub;
            int nsub = 0;
            if (a < 0) {
                a += 2;
                ++nsub;
            }
            int b = i;
            int c = i + j + p.add;
            int nadd = 0;
            if (c >= 2) {
                c -= 2;
                ++nadd;
            }
            ll pn = p.n / 2;
            if (p.n % 2 < c)
                --pn;
            if ((a ^ b ^ c) == 0)
                res = (res + Solve({pn, nadd, nsub})) % mod;
        }
    M.emplace(p, res);
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        ll n;
        cin >> n;
        cout << Solve({n, 0, 0}) - 1 << "\n";
    }
    return 0;
}
