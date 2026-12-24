#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    map<string, int> M;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        ++M[s];
    }
    int mx = 0;
    for (auto val : M | views::values)
        mx = max(mx, val);
    cout << mx << "\n";
    return 0;
}
