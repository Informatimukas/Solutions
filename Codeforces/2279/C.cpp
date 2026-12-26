#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr ll Inf = 1000000000000000000ll;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, l;
        cin >> n >> l;
        --l;
        vector<int> a(n);
        for (auto& x : a)
            cin >> x;
        ranges::sort(a);
        int sq = 1;
        while (sq * sq <= l)
            ++sq;
        --sq;
        vector dsum(sq + 2, 0ll);
        vector dcnt(sq + 2, 0ll);
        for (int i = 0; i + 1 < a.size(); i++) {
            int to = min(a[i], sq);
            dsum[0] += a[i];
            dsum[to + 1] -= a[i];
            dcnt[0]++;
            dcnt[to + 1]--;
        }
        ll sum = 0, cnt = 0;
        ll res = Inf;
        for (int i = 0; i <= sq; i++) {
            sum += dsum[i];
            cnt += dcnt[i];
            ll cand = sum - i * cnt;
            ll oth = i == 0 ? a.back() : l / i;
            if (a.back() > oth)
                cand += a.back() - oth;
            res = min(res, cand);
        }
        cout << res << "\n";
    }
    return 0;
}
