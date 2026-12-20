#include <bits/stdc++.h>
using namespace std;

int Solve(int v, int p, const vector<int>& a, vector<int>& tk, vector<int>& par) {
    if (tk[v] == 2)
        return 0;
    if (tk[v] == 1) {
        int res = 1;
        int cur = p;
        do {
            ++res;
            cur = par[cur];
        } while (cur != v);
        return res;
    }
    tk[v] = 1;
    par[v] = p;
    int res = Solve(a[v], v, a, tk, par);
    tk[v] = 2;
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    vector<int> tk(n + 1);
    vector<int> par(n + 1);
    int res = 0;
    for (int i = 1; i <= n; i++)
        res += Solve(i, 0, a, tk, par);
    cout << res << "\n";
    return 0;
}
