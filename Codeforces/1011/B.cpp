#include <bits/stdc++.h>
using namespace std;

int Get(const array<int, 105>& cnt, int days) {
    int res = 0;
    for (auto x : cnt)
        res += x / days;
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    array<int, 105> cnt{};
    for (int i = 0; i < m; i++) {
        int a;
        cin >> a;
        ++cnt[a];
    }
    int d = 1;
    while (Get(cnt, d) >= n)
        ++d;
    --d;
    cout << d << "\n";
    return 0;
}
