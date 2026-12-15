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
    vector<int> b(m);
    for (auto& x : b)
        cin >> x;
    int pnt = 0;
    int cnt = 0;
    for (auto x : b) {
        while (pnt < n && a[pnt] <= x) {
            ++cnt;
            ++pnt;
        }
        if (cnt > 0)
            --cnt;
    }
    cnt += n - pnt;
    cout << cnt << "\n";
    return 0;
}
