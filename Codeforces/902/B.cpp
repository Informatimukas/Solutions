#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 2; i <= n; i++)
        cin >> p[i];
    vector<int> c(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> c[i];
    int res = 1;
    for (int i = 2; i <= n; i++)
        res += c[p[i]] != c[i];
    cout << res << "\n";
    return 0;
}
