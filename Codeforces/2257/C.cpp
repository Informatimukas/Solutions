#include <bits/stdc++.h>
using namespace std;

struct node {
    vector<int> neigh;
    int lef, rig;
};

void Traverse(vector<node>& nodes, int v, int& cur) {
    nodes[v].lef = ++cur;
    for (auto u : nodes[v].neigh)
        Traverse(nodes, u, cur);
    nodes[v].rig = cur;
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
        for (int i = 2; i <= n; i++) {
            int p;
            cin >> p;
            nodes[p].neigh.push_back(i);
        }
        int cur = 0;
        Traverse(nodes, 1, cur);
        int m;
        cin >> m;
        vector<int> a(m);
        for (auto& x : a)
            cin >> x;
        ranges::sort(a, {}, [&](auto&& x) { return nodes[x].lef; });
        int root = a.size() == 1 ? a[0] : -1;
        for (int i = 1; i < a.size(); i++)
            if (nodes[a[i]].rig <= nodes[a[i - 1]].rig) {
                root = a[i - 1];
                break;
            }
        cout << a.size() - (root != -1);
        for (auto x : a)
            if (x != root)
                cout << " " << x;
        cout << "\n";
    }
    return 0;
}
