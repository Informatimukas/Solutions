#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n + 2);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    vector<ii> res;
    vector<int> S;
    for (int i = 1; i <= n + 1; i++) {
        while (S.size() < a[i])
            S.push_back(i);
        while (S.size() > a[i]) {
            res.emplace_back(S.back(), i - 1);
            S.pop_back();
        }
    }
    cout << res.size() << "\n";
    for (auto& [a, b] : res)
        cout << a << " " << b << "\n";
    return 0;
}
