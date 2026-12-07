#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

int getSame(const set<int>& A, const set<int>& B) {
    auto it1 = A.begin(), it2 = B.begin();
    while (*it1 != *it2)
        if (*it1 < *it2)
            ++it1;
        else ++it2;
    return *it1;
}

void Erase(map<int, set<int>>& M, int a, int b) {
    M[a].erase(b);
    M[b].erase(a);
}

vector<vector<int>> Rot(const vector<vector<int>>& B) {
    vector res(B.size(), vector<int>(B[0].size()));
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B.size(); j++)
            res[B.size() - 1 - j][i] = B[i][j];
    return res;
}

ii Solve(const vector<vector<int>>& B, int id) {
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B.size(); j++)
            if (B[i][j] == id)
                return {i, j};
    return {-1, -1};
}

ii Diff(const ii& a, const ii& b) {
    return {a.first - b.first, a.second - b.second};
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    map<int, set<int>> M;
    string s;
    while (cin >> s) {
        for (auto& ch : s)
            if (!isdigit(ch))
                ch = ' ';
        stringstream ss(s);
        int v;
        ss >> v;
        int u;
        while (ss >> u) {
            M[v].insert(u);
            M[u].insert(v);
        }
    }
    int v = -1;
    for (auto& [key, val] : M)
        if (val.size() == 2) {
            v = key;
            break;
        }
    vector<deque<int>> seq;
    deque cur = {v};
    while (!cur.empty()) {
        seq.push_back(cur);
        deque<int> nxt;
        for (int i = 0; i + 1 < cur.size(); i++) {
            int got = getSame(M[cur[i]], M[cur[i + 1]]);
            Erase(M, got, cur[i]);
            Erase(M, got, cur[i + 1]);
            nxt.push_back(got);
        }
        if (!M[cur[0]].empty()) {
            int got = *M[cur[0]].begin();
            Erase(M, got, cur[0]);
            nxt.push_front(got);
        }
        if (!M[cur.back()].empty()) {
            int got = *M[cur.back()].begin();
            Erase(M, got, cur.back());
            nxt.push_back(got);
        }
        cur = nxt;
    }
    int i = 0;
    while (seq[i + 1].size() > seq[i].size())
        ++i;
    vector<ii> needed = {{}, {47, 30}, {29, 59}, {56, 35}};
    vector B(i + 1, vector<int>(i + 1));
    for (int j = 0; j <= i; j++)
        for (int r = 0, c = j; c >= 0; r++, c--)
            B[r][c] = seq[j][r];
    for (int j = i + 1; j < seq.size(); j++)
        for (int r = j - i, c = i; r <= i; r++, c--)
            B[r][c] = seq[j][i - c];
    for (int d = 0; d < 4; d++) {
        if (Diff(needed[1], needed[2]) == Diff(Solve(B, 1), Solve(B, 2)) &&
            Diff(needed[1], needed[3]) == Diff(Solve(B, 1), Solve(B, 3))) {
            ii got = Diff(Solve(B, 2026), Solve(B, 1));
            got.first += needed[1].first;
            got.second += needed[1].second;
            cout << got.first << "," << got.second << endl;
        }
        B = Rot(B);
    }
    return 0;
}
