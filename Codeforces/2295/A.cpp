#include <bits/stdc++.h>
using namespace std;

constexpr int Inf = 1000000000;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        int res = Inf;
        while (n--) {
            int a;
            cin >> a;
            if (a % 3 != 2)
                res = min(res, a);
        }
        cout << (res < Inf ? res : -1) << "\n";
    }
    return 0;
}
