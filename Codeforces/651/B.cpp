#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    constexpr int Maxn = 1005;
    int n;
    cin >> n;
    array<int, Maxn> cnt{};
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        ++cnt[a];
    }
    int cur = 0, res = 0;
    for (int i = 1; i < Maxn; i++) {
        int tk = min(cur, cnt[i]);
        res += tk;
        cur += cnt[i] - tk;
    }
    cout << res << "\n";
    return 0;
}
