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
    if (k == 1) {
        cout << *ranges::min_element(a) << "\n";
        return 0;
    }
    if (k >= 3) {
        cout << *ranges::max_element(a) << "\n";
        return 0;
    }
    cout << max(a[0], a[n - 1]) << "\n";
    return 0;
}
