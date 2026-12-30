#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr ll mod = 1000000007;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector A(n, vector<ll>(m));
        for (auto& V : A)
            for (auto& x : V) {
                cin >> x;
                x = (x + mod) % mod;
            }
        ll res = 0;
        ll coef = 1;
        if (n % 2 == 0)
            coef = coef * (mod - 1) % mod;
        if (m % 2 == 0)
            coef = coef * (mod - 1) % mod;
        vector S1(n, vector<ll>(m));
        vector S2(n, vector<ll>(m));
        vector S3(n, vector<ll>(m));
        vector S4(n, vector<ll>(m));
        for (int i = 0; i < n; i++)
            for (int j = m - 1; j >= 0; j--) {
                int rj = m - 1 - j;
                if (i % 2 == 0 && rj % 2 == 0)
                    S1[i][j] = A[i][j];
                if (i > 0)
                    S1[i][j] = (S1[i][j] + S1[i - 1][j]) % mod;
                if (j + 1 < m)
                    S1[i][j] = (S1[i][j] + S1[i][j + 1]) % mod;
                if (i > 0 && j + 1 < m)
                    S1[i][j] = (S1[i][j] - S1[i - 1][j + 1] + mod) % mod;
            }
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                if (i % 2 == 0 && j % 2 == 0)
                    S2[i][j] = A[i][j];
                if (i > 0)
                    S2[i][j] = (S2[i][j] + S2[i - 1][j]) % mod;
                if (j > 0)
                    S2[i][j] = (S2[i][j] + S2[i][j - 1]) % mod;
                if (i > 0 && j > 0)
                    S2[i][j] = (S2[i][j] - S2[i - 1][j - 1] + mod) % mod;
            }
        for (int i = n - 1; i >= 0; i--)
            for (int j = 0; j < m; j++) {
                int ri = n - 1 - i;
                if (ri % 2 == 0 && j % 2 == 0)
                    S3[i][j] = A[i][j];
                if (i + 1 < n)
                    S3[i][j] = (S3[i][j] + S3[i + 1][j]) % mod;
                if (j > 0)
                    S3[i][j] = (S3[i][j] + S3[i][j - 1]) % mod;
                if (i + 1 < n && j > 0)
                    S3[i][j] = (S3[i][j] - S3[i + 1][j - 1] + mod) % mod;
            }
        for (int i = n - 1; i >= 0; i--)
            for (int j = m - 1; j >= 0; j--) {
                int ri = n - 1 - i;
                int rj = m - 1 - j;
                if (ri % 2 == 0 && rj % 2 == 0)
                    S4[i][j] = A[i][j];
                if (i + 1 < n)
                    S4[i][j] = (S4[i][j] + S4[i + 1][j]) % mod;
                if (j + 1 < m)
                    S4[i][j] = (S4[i][j] + S4[i][j + 1]) % mod;
                if (i + 1 < n && j + 1 < m)
                    S4[i][j] = (S4[i][j] - S4[i + 1][j + 1] + mod) % mod;
            }
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                int ri = n - 1 - i;
                int rj = m - 1 - j;
                if (i % 2 == 0 && j % 2 == 0 && ri % 2 == 0 && rj % 2 == 0)
                    res = (res + A[i][j] * A[i][j] % mod * coef) % mod;
                if (ri % 2 == 0 && j % 2 == 0 && i > 0)
                    res = (res + A[i][j] * S1[i - 1][j] % mod * coef) % mod;
                if (ri % 2 == 0 && rj % 2 == 0 && j > 0)
                    res = (res + A[i][j] * S2[i][j - 1] % mod * coef) % mod;
                if (i % 2 == 0 && rj % 2 == 0 && i + 1 < n)
                    res = (res + A[i][j] * S3[i + 1][j] % mod * coef) % mod;
                if (i % 2 == 0 && j % 2 == 0 && j + 1 < m)
                    res = (res + A[i][j] * S4[i][j + 1] % mod * coef) % mod;
            }
        cout << res << "\n";
    }
    return 0;
}
