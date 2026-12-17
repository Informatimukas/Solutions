#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    set<int> X, Y;
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        X.insert(x);
        Y.insert(y);
        cout << static_cast<ll>(n - X.size()) * (n - Y.size()) << (i + 1 < m ? ' ' : '\n');
    }
    return 0;
}
