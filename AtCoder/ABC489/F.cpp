#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using llll = pair<ll, ll>;

constexpr int mod = 6;
constexpr ll Inf = 2000000000000000000ll;

struct pos {
    int st{};
    ll len{};
    array<ll, mod> cnt{};
};

pos Solve(const string& s, const vector<pos>& dp, int lvl, ll& need) {
    if (dp[lvl].len <= need) {
        need -= dp[lvl].len;
        return dp[lvl];
    }
    pos cur;
    for (auto ch : s) {
        if (need <= 0)
            return cur;
        if (ch == 'L') {
            cur.st = (cur.st + mod - 1) % mod;
            ++cur.len;
            --need;
        } else if (ch == 'R') {
            cur.st = (cur.st + 1) % mod;
            ++cur.len;
            --need;
        } else {
            auto got = Solve(s, dp, lvl - 1, need);
            for (int i = 0; i < mod; i++)
                cur.cnt[(cur.st + i) % mod] += got.cnt[i];
            cur.st = (cur.st + got.st) % mod;
            cur.len += got.len;
        }
    }
    return cur;
}

ll F(const array<llll, 3>& a, ll x) {
    ll res = 0;
    for (auto& [fir, sec] : a)
        res += max(fir - x, sec) - min(fir - x, sec);
    return res;
}

ll bestSolve(const array<llll, 3>& a, ll l, ll r) {
    if (r - l <= 3) {
        ll res = Inf;
        for (auto i = l; i <= r; i++)
            res = min(res, F(a, i));
        return res;
    }
    ll q1 = (2 * l + r) / 3, q2 = (l + 2 * r) / 3;
    ll res1 = F(a, q1), res2 = F(a, q2);
    return res1 <= res2 ? bestSolve(a, l, q2 - 1) : bestSolve(a, q1 + 1, r);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int k;
    ll w;
    cin >> k >> w;
    vector<pos> dp(k + 1);
    dp[0].len = 1;
    dp[0].cnt[0]++;
    for (int lvl = 1; lvl <= k; lvl++) {
        pos& cur = dp[lvl];
        for (auto ch : s)
            if (ch == 'L') {
                cur.st = (cur.st + mod - 1) % mod;
                ++cur.len;
            } else if (ch == 'R') {
                cur.st = (cur.st + 1) % mod;
                ++cur.len;
            } else {
                for (int i = 0; i < mod; i++)
                    cur.cnt[(cur.st + i) % mod] += dp[lvl - 1].cnt[i];
                cur.st = (cur.st + dp[lvl - 1].st) % mod;
                cur.len += dp[lvl - 1].len;
                if (cur.len > w)
                    break;
            }
    }
    auto res = Solve(s, dp, k, w);
    ll lim024 = min({res.cnt[0], res.cnt[2], res.cnt[4]});
    ll ans1 = bestSolve({llll{res.cnt[0], res.cnt[3]},
    {res.cnt[2], res.cnt[5]},
    {res.cnt[4], res.cnt[1]}}, 0, lim024);
    ll lim135 = min({res.cnt[1], res.cnt[3], res.cnt[5]});
    ll ans2 = bestSolve({llll{res.cnt[1], res.cnt[4]},
    {res.cnt[3], res.cnt[0]},
    {res.cnt[5], res.cnt[2]}}, 0, lim135);
    cout << min(ans1, ans2) << "\n";
    return 0;
}
