#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

void Traverse(int v, const vector<vector<int>>& neigh, vector<int>& tk, int& cur) {
    if (tk[v])
        return;
    for (auto u : neigh[v])
        Traverse(u, neigh, tk, cur);
    tk[v] = ++cur;
}

void Solve(int v, vector<vector<int>>& neigh, vector<bool>& solved,
    const vector<int>& tk, vector<ii>& res) {
    if (solved[v])
        return;
    for (auto u : neigh[v])
        Solve(u, neigh, solved, tk, res);
    solved[v] = true;
    ranges::sort(neigh[v], greater(), [&](auto&& x) { return tk[x]; });
    for (auto u : neigh[v]) {
        if (tk[v] > tk[u])
            break;
        res.emplace_back(v, u);
    }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> neigh1(n + 1);
        vector<vector<int>> neigh2(n + 1);
        vector<int> tk(n + 1);
        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            neigh1[a].push_back(b);
        }
        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            neigh2[a].push_back(b);
        }
        int cur = 0;
        for (int i = 1; i <= n; i++)
            if (!tk[i])
                Traverse(i, neigh2, tk, cur);
        vector<ii> res;
        vector<bool> solved(n + 1);
        for (int i = 1; i <= n; i++)
            if (!solved[i])
                Solve(i, neigh1, solved, tk, res);
        cout << res.size() << "\n";
        for (auto& [a, b] : res)
            cout << a << " " << b << "\n";
    }
    return 0;
}
