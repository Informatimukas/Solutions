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
    vector<ll> H(n);
    for (auto& x : H)
        cin >> x;
    vector<ll> W(n);
    for (auto& x : W)
        cin >> x;
    vector<llll> seq;
    ll sum = 0, res = 0;
    for (int i = 0; i < n; i++) {
        ll h = H[i], w = W[i];
        ll ways = h * (h + 1) / 2 % mod * (w * (w + 1) / 2 % mod) % mod;
        res = (res + ways) % mod;
        ll cnt = w;
        while (!seq.empty() && seq.back().first > h) {
            sum = (sum - seq.back().first * (seq.back().first + 1) / 2 % mod * seq.back().second % mod + mod) % mod;
            sum = (sum + h * (h + 1) / 2 % mod * seq.back().second % mod) % mod;
            cnt = (cnt + seq.back().second) % mod;
            seq.pop_back();
        }
        res = (res + sum * w) % mod;
        seq.emplace_back(h, cnt);
        sum = (sum + h * (h + 1) / 2 % mod * w) % mod;
    }
    cout << res << "\n";
    return 0;
}
