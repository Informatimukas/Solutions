#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string a;
        string b;
        cin >> a >> b;
        array<vector<int>, 2> A, B;
        for (int i = 0; i < n; i++) {
            if (a[i] == '1')
                A[i % 2].push_back(i);
            if (b[i] == '1')
                B[i % 2].push_back(i);
        }
        if (A[0].size() != B[0].size() || A[1].size() != B[1].size()) {
            cout << "-1\n";
            continue;
        }
        ll res = 0;
        for (int z = 0; z < 2; z++)
            for (int i = 0; i < A[z].size(); i++)
                res += abs(A[z][i] - B[z][i]);
        cout << res / 2 << "\n";
    }
    return 0;
}
