#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

constexpr int Inf = 1000000000;

void Update(vector<int>& st, int v, int l, int r, int key, int val) {
    if (l == r)
        st[v] = max(st[v], val);
    else {
        int m = (l + r) / 2;
        if (key <= m)
            Update(st, 2 * v, l, m, key, val);
        else Update(st, 2 * v + 1, m + 1, r, key, val);
        st[v] = max(st[2 * v], st[2 * v + 1]);
    }
}

int Get(const vector<int>& st, int v, int l, int r, int a, int b) {
    if (l == a && r == b)
        return st[v];
    int m = (l + r) / 2;
    if (b <= m)
        return Get(st, 2 * v, l, m, a, b);
    if (m + 1 <= a)
        return Get(st, 2 * v + 1, m + 1, r, a, b);
    return max(Get(st, 2 * v, l, m, a, m), Get(st, 2 * v + 1, m + 1, r, m + 1, b));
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
        vector<int> a(n);
        for (auto& x : a)
            cin >> x;
        vector<int> nxt(n);
        stack<int> S;
        for (int i = n - 1; i >= 0; i--) {
            while (!S.empty() && a[i] > a[S.top()])
                S.pop();
            nxt[i] = S.empty() ? n : S.top();
            S.push(i);
        }
        vector<vector<ii>> add(n + 1);
        vector st(4 * (n + 1), -Inf);
        add[0].emplace_back(0, 0);
        add[1].emplace_back(0, 1);
        for (int i = 0; i <= n; i++) {
            for (auto& [key, val] : add[i])
                Update(st, 1, 0, n, key, val);
            if (i == n)
                break;
            int got = Get(st, 1, 0, n, 0, a[i]) + 1;
            add[i + 1].emplace_back(a[i], got);
            if (nxt[i] < n)
                add[nxt[i] + 1].emplace_back(a[i], got + 1);
        }
        cout << Get(st, 1, 0, n, 0, n) << "\n";
    }
    return 0;
}
