#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int l, r;
        cin >> l >> r;
        int s = 0;
        for (int i = l; i <= r; i++)
            s += i;
        int res = 0;
        while (s < l) {
            ++res;
            s -= l++;
        }
        while (s > r) {
            ++res;
            s -= r--;
        }
        cout << res << "\n";
    }
    return 0;
}
