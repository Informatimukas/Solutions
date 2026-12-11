#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;
using ll = long long;

const vector dx = {-1, 0, 1, 0};
const vector dy = {0, -1, 0, 1};
const string symbs = ""

void Inc(int& blocked, int& good, int x) {
    if (x == -1)
        ++blocked;
    if (x == 1)
        ++good;
}

void Check(const vector<string>& B, vector<vector<int>>& H, vector<vector<int>>& V,
    vector<vector<bool>>& tk, queue<ii>& Q, ii p) {
    if (p.first < 0 || p.first >= B.size() || p.second < 0 || p.second >= B[0].length() ||
        tk[p.first][p.second] || B[p.first][p.second] == '#')
        return;
    int blocked = 0, good = 0;
    Inc(blocked, good, H[p.first][p.second]);
    Inc(blocked, good, H[p.first + 1][p.second]);
    Inc(blocked, good, V[p.first][p.second]);
    Inc(blocked, good, V[p.first][p.second + 1]);
    if (blocked == 2 || good == 2) {
        Q.push(p);
        int def = blocked == 2 ? 1 : -1;
        if (!H[p.first][p.second])
            H[p.first][p.second] = def;
        if (!H[p.first + 1][p.second])
            H[p.first + 1][p.second] = def;
        if (!V[p.first][p.second])
            V[p.first][p.second] = def;
        if (!V[p.first][p.second + 1])
            V[p.first][p.second + 1] = def;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    string s;
    vector<string> B;
    while (cin >> s)
        B.push_back(s);
    int n = B.size(), m = B[0].length();
    vector H(n + 1, vector(m + 1, 0));
    vector V(n + 1, vector(m + 1, 0));
    vector tk(n, vector(m, false));
    queue<ii> Q;
    for (int i = 0; i < n; i++)
        V[i][0] = V[i][m] = -1;
    for (int j = 0; j < m; j++)
        H[0][j] = H[n][j] = -1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (B[i][j] == '#')
                V[i][j] = V[i][j + 1] = H[i][j] = H[i + 1][j] = -1;
            else if (B[i][j] == '')
                if (B[i][j] != '.') {
                int below, right;
                if (B[i][j] == 'F' || B[i][j] == '7')
                    below = 1;
                else below = -1;
                if (B[i][j] == 'F' || B[i][j] == 'L')
                    right = 1;
                else right = -1;
                H[i + 1][j] = below;
                H[i][j] = -below;
                V[i][j + 1] = right;
                V[i][j] = -right;
                tk[i][j] = true;
                Q.emplace(i, j);
            }

    return 0;
}
