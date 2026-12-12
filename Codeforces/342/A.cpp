#include <bits/stdc++.h>
using namespace std;

void Take(array<int, 8>& cnt, int a, int b, int c, vector<array<int, 3>>& res) {
    while (cnt[a] > 0 && cnt[b] > 0 && cnt[c] > 0) {
        res.push_back({a, b, c});
        --cnt[a];
        --cnt[b];
        --cnt[c];
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    array<int, 8> cnt{};
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        ++cnt[a];
    }
    vector<array<int, 3>> res;
    Take(cnt, 1, 3, 6, res);
    Take(cnt, 1, 2, 6, res);
    Take(cnt, 1, 2, 4, res);
    if (res.size() * 3 == n)
        for (auto& a : res)
            cout << a[0] << " " << a[1] << " " << a[2] << "\n";
    else cout << "-1\n";
    return 0;
}
