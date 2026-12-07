#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (auto& x : a)
        cin >> x;
    ranges::sort(a);
    vector<int> b(m);
    for (auto& x : b)
        cin >> x;
    ranges::sort(b);
    int tl = max(2 * a[0], a.back());
    if (tl < b[0])
        cout << tl << "\n";
    else cout << "-1\n";
    return 0;
}
