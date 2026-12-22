#include <bits/stdc++.h>
using namespace std;

constexpr int Inf = 1000000000;

struct node {
    int c{};
    vector<int> neigh;
    bool win{};
    int ans{};
};

int Traverse(vector<node>& nodes, int v, int p) {
    bool was = false;
    int res = nodes[v].win;
    for (auto u : nodes[v].neigh) {
        if (u == p)
            continue;
        was = true;
        if (nodes[v].c < nodes[u].c || nodes[v].c - 1 > nodes[u].c)
            return Inf;
        nodes[u].win = nodes[v].c > nodes[u].c;
        auto got = Traverse(nodes, u, v);
        if (got >= Inf)
            return Inf;
        res += got;
    }
    return (!was && !nodes[v].win) ? Inf : res;
}

void Solve(vector<node>& nodes, int v, int p, int& l, int& r) {
    if (nodes[v].win)
        nodes[v].ans = r--;
    else nodes[v].ans = l++;
    for (auto u : nodes[v].neigh) {
        if (u == p)
            continue;
        Solve(nodes, u, v, l, r);
    }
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
            cin >> nodes[i].c;
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            cin >> a >> b;
            nodes[a].neigh.push_back(b);
            nodes[b].neigh.push_back(a);
        }
        int root = 1;
        for (int i = 2; i <= n; i++)
            if (nodes[i].c > nodes[root].c ||
                nodes[i].c == nodes[root].c && nodes[i].neigh.size() < nodes[root].neigh.size())
                root = i;
        nodes[root].win = true;
        if (Traverse(nodes, root, 0) != nodes[root].c) {
            cout << "-1\n";
            continue;
        }
        int l = 1, r = n;
        Solve(nodes, root, 0, l, r);
        for (int i = 1; i <= n; i++)
            cout << nodes[i].ans << (i + 1 <= n ? ' ' : '\n');
    }
    return 0;
}
