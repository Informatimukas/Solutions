#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using llll = pair<ll, ll>;

constexpr ll mod = 1000000007;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<llll> seq;
    ll sum = 0, res = 0;
    for (int i = 0; i < n; i++) {
        ll h, w;
        cin >> h >> w;
        ll ways = h * (h + 1) / 2 % mod * (w * (w + 1) / 2 % mod) % mod;
        res = (res + ways) % mod;
        ll cnt = w;
        while (!seq.empty() && seq.back().first > h) {
            ways = (ways - seq.back().first * (seq.back().first + 1) / 2 % mod * seq.back().second % mod + mod) % mod;
            ways = (ways + h * (h + 1) / 2 % mod * seq.back().second % mod) % mod;
            cnt = (cnt + seq.back().second) % mod;
            seq.pop_back();
        }
        res = (res + sum * w) % mod;
        seq.emplace_back(h, cnt);
        sum = ()
    }
    return 0;
}
