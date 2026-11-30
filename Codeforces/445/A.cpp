#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> B(n);
    for (auto& x : B)
        cin >> x;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            if (B[i][j] == '.')
                B[i][j] = (i + j) % 2 == 0 ? 'B' : 'W';
        cout << B[i] << "\n";
    }
    return 0;
}
