#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b;
    int c, d;
    cin >> a >> b >> c >> d;
    for (int i = 1; i <= 10000000; i++)
        if (i >= b && (i - b) % a == 0 && i >= d && (i - d) % c == 0) {
            cout << i << "\n";
            return 0;
        }
    cout << "-1\n";
    return 0;
}
