#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ii = pair<int, int>;

struct node {
    vector<int> neigh;
    int a{};
};

set<ii> Solve(const vector<node>& nodes, int v) {
    if (nodes[v].neigh.empty())
        return {{nodes[v].a, v}};
    set<ii> S;
    for (auto u : nodes[v].neigh) {
        auto got = Solve(nodes, u);
        if (S.size() < got.size())
            swap(S, got);
        S.insert(got.begin(), got.end());
    }
    if (S.begin()->first < nodes[v].a) {
        S.erase(S.begin());
        S.insert({nodes[v].a, v});
    }
    return S;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<node> nodes(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> nodes[i].a;
        for (int i = 2; i <= n; i++) {
            int p;
            cin >> p;
            nodes[p].neigh.push_back(i);
        }
        auto got = Solve(nodes, 1);
        vector<ll> res(n + 1, -1);
        vector taken(n + 1, false);
        ll sum = 0;
        for (auto& [key, value] : got) {
            taken[value] = true;
            sum += key;
        }
        vector<int> seq;
        for (int i = 1; i <= n; i++)
            if (!taken[i])
                seq.push_back(nodes[i].a);
        ranges::sort(seq);
        for (int i = got.size(); i <= n; i++) {
            res[i] = sum;
            if (i < n) {
                sum += seq.back();
                seq.pop_back();
            }
        }
        for (int i = 1; i <= n; i++)
            cout << res[i] << (i + 1 <= n ? ' ' : '\n');
    }
    return 0;
}
