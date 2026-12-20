#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;
using ll = long long;

constexpr int Maxn = 1000000;

void Add(vector<int>& BIT, int x) {
    for (int i = x; i < BIT.size(); i += i & -i)
        ++BIT[i];
}

int Get(const vector<int>& BIT, int x) {
    int res = 0;
    for (int i = x; i > 0; i -= i & -i)
        res += BIT[i];
    return res;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> has(Maxn);
    vector<int> BIT(Maxn);
    vector<ii> sl(n);
    for (int i = 0; i < n; i++) {
        cin >> sl[i].first >> sl[i].second;
        has[sl[i].first + sl[i].second].push_back(sl[i].first);
    }
    ranges::sort(sl, greater());
    int cur = Maxn - 1;
    ll res = 0;
    for (auto& [s, l] : sl) {
        while (cur >= s + m) {
            for (auto add : has[cur])
                Add(BIT, add);
            --cur;
        }
        res += Get(BIT, s + l);
    }
    cout << res << "\n";
    return 0;
}
