#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    ll b;
    cin >> b;
    int res = 0;
    for (ll i = 1; i * i <= b; i++)
        if (b % i == 0) {
            ++res;
            if (i != b / i)
                ++res;
        }
    cout << res << "\n";
    return 0;
}
