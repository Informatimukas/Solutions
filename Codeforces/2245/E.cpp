#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct node {
    vector<int> neigh;
    ll good{};
};

ll Get(const node& nod) {
    return nod.neigh.size() % 2 ? 1 : nod.good;
}

void Traverse1(vector<node>& nodes, int v, int p) {
    for (auto u : nodes[v].neigh) {
        if (u == p)
            continue;
        Traverse1(nodes, u, v);
        nodes[v].good += Get(nodes[u]);
    }
}

ll Traverse2(vector<node>& nodes, int v, int p, ll tp) {
    nodes[v].good += tp;
    ll res = nodes[v].neigh.size() % 2 ? nodes[v].good : 0;
    for (auto u : nodes[v].neigh) {
        if (u == p)
            continue;
        nodes[v].good -= Get(nodes[u]);
        res += Traverse2(nodes, u, v, Get(nodes[v]));
        nodes[v].good += Get(nodes[u]);
    }
    nodes[v].good -= tp;
    return res;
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
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            cin >> a >> b;
            nodes[a].neigh.push_back(b);
            nodes[b].neigh.push_back(a);
        }
        Traverse1(nodes, 1, 0);
        cout << Traverse2(nodes, 1, 0, 0) / 2 << "\n";
    }
    return 0;
}
