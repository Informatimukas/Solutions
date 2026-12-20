#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> L, R;
    for (int i = 0; i < n; i++) {
        int l, r;
        cin >> l >> r;
        R.push_back(l);
        L.push_back(r);
    }
    ranges::sort(L);
    ranges::sort(R);
    while (q--) {
        int l, r;
        cin >> l >> r;
        int lef = distance(L.begin(), ranges::upper_bound(L, l));
        int rig = distance(ranges::lower_bound(R, r), R.end());
        cout << lef + rig << "\n";
    }
    return 0;
}
