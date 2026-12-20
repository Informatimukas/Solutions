#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto& x : a)
        cin >> x;
    if (ranges::all_of(a.begin() + k - 1, a.end(), [&](auto&& x) { return x == a[k - 1]; })) {
        int pnt = k - 1;
        while (pnt > 0 && a[pnt - 1] == a[pnt])
            --pnt;
        cout << pnt << "\n";
    } else cout << "-1\n";
    return 0;
}
