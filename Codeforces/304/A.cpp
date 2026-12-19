#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int res = 0;
    for (int a = 1; a <= n; a++) {
        int c = a;
        for (int b = a; c <= n; b++) {
            c = max(c, b);
            while (c * c < a * a + b * b)
                ++c;
            res += c * c == a * a + b * b;
        }
    }
    cout << res << "\n";
    return 0;
}
