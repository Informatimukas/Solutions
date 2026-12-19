#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;
using ll = long long;

const vector dx = {-1, 0, 1, 0};
const vector dy = {0, -1, 0, 1};

struct state {
    vector<vector<int>> H, V;
    vector<vector<bool>> tk;
};

bool Fill(int r, int c, const vector<vector<int>>& H, const vector<vector<int>>& V,
    const vector<vector<bool>>& fullCell, vector<vector<bool>>& tk) {
    if (!fullCell[r][c])
        return true;
    if (tk[r][c])
        return false;
    tk[r][c] = true;
    if (H[r][c] == 1)
        if (Fill(r - 1, c, H, V, fullCell, tk))
            return true;
    if (H[r + 1][c] == 1)
        if (Fill(r + 1, c, H, V, fullCell, tk))
            return true;
    if (V[r][c] == 1)
        if (Fill(r, c - 1, H, V, fullCell, tk))
            return true;
    if (V[r][c + 1] == 1)
        if (Fill(r, c + 1, H, V, fullCell, tk))
            return true;
    return false;
}

bool stillCorrect(int r, int c, const vector<vector<int>>& H, const vector<vector<int>>& V,
    const vector<vector<bool>>& fullCell) {
    vector tk(H.size(), vector(H[0].size(), false));
    if (Fill(r, c, H, V, fullCell, tk))
        return true;
    for (int i = 0; i < H.size(); i++)
        for (int j = 0; j < H[i].size(); j++)
            if (fullCell[i][j] && !tk[i][j])
                return false;
    return true;
}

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
        tk[p.first][p.second] = true;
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

char getSymbol(int r, int c, const vector<vector<int>>& H, const vector<vector<int>>& V) {
    if (H[r][c] == 1 && H[r + 1][c] == 1)
        return '|';
    if (V[r][c] == 1 && V[r][c + 1] == 1)
        return '-';
    if (H[r + 1][c] == 1 && V[r][c + 1] == 1)
        return 'F';
    if (H[r + 1][c] == 1 && V[r][c] == 1)
        return '7';
    if (H[r][c] == 1 && V[r][c + 1] == 1)
        return 'L';
    if (H[r][c] == 1 && V[r][c] == 1)
        return 'J';
    return '?';
}

int Eval(int r, int c, const vector<vector<int>>& H, const vector<vector<int>>& V) {
    int mult = (r + 1000 * c + 1);
    int sym;
    if (H[r][c] == 1 && H[r + 1][c] == 1)
        sym = 2;
    else if (V[r][c] == 1 && V[r][c + 1] == 1)
        sym = 3;
    else if (H[r + 1][c] == 1 && V[r][c + 1] == 1)
        sym = 5;
    else if (H[r + 1][c] == 1 && V[r][c] == 1)
        sym = 7;
    else if (H[r][c] == 1 && V[r][c + 1] == 1)
        sym = 11;
    else if (H[r][c] == 1 && V[r][c] == 1)
        sym = 13;
    else {
        cout << r << " " << c << " failed" << endl;
        cout << "above " << H[r][c] << endl;
        cout << "below " << H[r + 1][c] << endl;
        cout << "left " << V[r][c] << endl;
        cout << "right " << V[r][c + 1] << endl;
        sym = 0;
    }
    return mult * sym;
}

bool Progress(const vector<string>& B, state& S, int r, int c) {
    queue<ii> Q;
    Check(B, S.H, S.V, S.tk, Q, {r, c});
    while (!Q.empty()) {
        ii p = Q.front();
        Q.pop();
        for (int i = 0; i < dx.size(); i++)
            Check(B, S.H, S.V, S.tk, Q, {p.first + dx[i], p.second + dy[i]});
    }
    return stillCorrect(r, c, S.H, S.V, S.tk);
}

bool checkClose(const vector<string>& B, state& mem, int r, int c) {
    return B[r][c] != '#' && !mem.tk[r][c] &&
        (mem.H[r][c] == 1 || mem.V[r][c] == 1 || mem.H[r + 1][c] == 1 || mem.V[r][c + 1] == 1);
}

bool Solve(const vector<string>& B, state& mem) {
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B[i].length(); j++)
            if (checkClose(B, mem, i, j)) {
                vector<state> goodStates;
                if (mem.H[i][j] == 0) {
                    state S = mem;
                    S.H[i][j] = 1;
                    if (Progress(B, S, i, j))
                        goodStates.push_back(S);
                }
                if (mem.H[i + 1][j] == 0) {
                    state S = mem;
                    S.H[i + 1][j] = 1;
                    if (Progress(B, S, i, j))
                        goodStates.push_back(S);
                }
                if (mem.V[i][j] == 0) {
                    state S = mem;
                    S.V[i][j] = 1;
                    if (Progress(B, S, i, j))
                        goodStates.push_back(S);
                }
                if (mem.V[i][j + 1] == 0) {
                    state S = mem;
                    S.V[i][j + 1] = 1;
                    if (Progress(B, S, i, j))
                        goodStates.push_back(S);
                }
                if (goodStates.size() == 1) {
                    mem = goodStates[0];
                    return Solve(B, mem);
                }
                if (goodStates.empty()) {
                    cout << "badsiz = 0 " << endl;
                    return false;
                }
            }
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B[i].length(); j++)
            if (!mem.tk[i][j] && B[i][j] != '#') {
                cout << "failed :( " << i << " " << j << endl;
                return false;
            }
    return true;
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
    vector tk(n + 1, vector(m + 1, false));
    queue<ii> Q;
    for (int i = 0; i < n; i++)
        V[i][0] = V[i][m] = -1;
    for (int j = 0; j < m; j++)
        H[0][j] = H[n][j] = -1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (B[i][j] == '#')
                V[i][j] = V[i][j + 1] = H[i][j] = H[i + 1][j] = -1;
            else if (B[i][j] == '-' || B[i][j] == '|') {
                int ver = B[i][j] == '-' ? 1 : -1;
                V[i][j] = V[i][j + 1] = ver;
                H[i][j] = H[i + 1][j] = -ver;
            } else if (B[i][j] != '.') {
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
            }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            Check(B, H, V, tk, Q, {i, j});
    while (!Q.empty()) {
        ii p = Q.front();
        Q.pop();
        for (int i = 0; i < dx.size(); i++)
            Check(B, H, V, tk, Q, {p.first + dx[i], p.second + dy[i]});
    }
    cout << "ended1" << endl;
    state mem;
    mem.H = H;
    mem.V = V;
    mem.tk = tk;
    if (!Solve(B, mem)) {
        cout << "failed :(" << endl;
        return 0;
    }
    ll res = 0;
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B[i].size(); j++)
            if (mem.tk[i][j])
                res += Eval(i, j, mem.H, mem.V);
    cout << "-= Result =-\n";
    cout << res << "\n";
    return 0;
}
