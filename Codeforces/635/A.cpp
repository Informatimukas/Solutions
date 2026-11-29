#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int r, c, n, k;
    cin >> r >> c >> n >> k;
    vector<ii> a(n);
    for (auto& [x, y] : a)
        cin >> x >> y;
    int res = 0;
    for (int i = 1; i <= r; i++)
        for (int i2 = i; i2 <= r; i2++)
            for (int j = 1; j <= c; j++)
                for (int j2 = j; j2 <= c; j2++)
                    if (ranges::count_if(a, [&](auto&& p) {
                        return i <= p.first && p.first <= i2 && j <= p.second && p.second <= j2;
                    }) >= k) ++res;
    cout << res << "\n";
    return 0;
}
