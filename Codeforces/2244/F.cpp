#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

optional<ii> Solve(int v, const vector<vector<int>>& neigh, const vector<int>& a) {
    if (neigh[v].empty())
        return {{a[v], a[v]}};
    vector<ii> seq;
    for (auto u : neigh[v]) {
        auto got = Solve(u, neigh, a);
        if (!got)
            return {};
        seq.push_back(*got);
    }
    int pnt = 0;
    for (int i = 1; i < seq.size(); i++)
        if (seq[i].first < seq[pnt].first)
            pnt = i;
    for (int i = 0; i + 1 < seq.size(); i++)
        if (seq[(pnt + i) % seq.size()].second >= seq[(pnt + i + 1) % seq.size()].first)
            return {};
    return {{seq[pnt].first, seq[(pnt - 1 + seq.size()) % seq.size()].second}};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<int>> neigh(n + 1);
        for (int i = 2; i <= n; i++) {
            int p;
            cin >> p;
            neigh[p].push_back(i);
        }
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        cout << (Solve(1, neigh, a) ? "YES" : "NO") << "\n";
    }
    return 0;
}
