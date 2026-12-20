#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    set<ii> S;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b)
            swap(a, b);
        S.insert({a, b});
    }
    cout << S.size() << "\n";
    return 0;
}
