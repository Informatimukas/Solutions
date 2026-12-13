#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ii = pair<int, int>;
using iV = pair<int, vector<ii>>;

const vector dx = {-1, 0, 1, 0};
const vector dy = {0, -1, 0, 1};
constexpr int Inf = 1000000000;

int Estimate(const vector<ii>& A, const vector<vector<int>>& best) {
    int res = 0;
    for (const auto & i : A) {
        assert(best[i.first][i.second] < Inf);
        res = max(res, best[i.first][i.second]);
    }
    return res;
}

vector<vector<int>> solveBack(const vector<string>& B) {
    queue<ii> Q;
    vector dist(B.size(), vector(B[0].length(), Inf));
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B[i].length(); j++)
            if (B[i][j] == 'S') {
                Q.emplace(i, j);
                dist[i][j] = 0;
            }
    while (!Q.empty()) {
        ii v = Q.front();
        Q.pop();
        for (int d = 0; d < dx.size(); d++) {
            ii u = {v.first + dx[d], v.second + dy[d]};
            if (B[u.first][u.second] != '#' &&
                dist[v.first][v.second] + 1 < dist[u.first][u.second]) {
                dist[u.first][u.second] = dist[v.first][v.second] + 1;
                Q.push(u);
            }
        }
    }
    return dist;
}

int Solve(const vector<string>& B, const vector<vector<int>>& best) {
    priority_queue<iV, vector<iV>, greater<>> Q;
    map<vector<ii>, int> dist;
    vector<ii> V;
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B[i].length(); j++)
            if (B[i][j] == '@')
                V.emplace_back(i, j);
    dist.emplace(V, 0);
    Q.emplace(Estimate(V, best), V);
    while (!Q.empty()) {
        V = Q.top().second;
        Q.pop();
        int d = dist[V];
        if (ranges::all_of(V, [&](auto&& x) {
            return B[x.first][x.second] == 'S';
        })) return d;
        for (int z = 0; z < dx.size(); z++) {
            vector<ii> U;
            for (auto& v : V) {
                ii u = {v.first + dx[z], v.second + dy[z]};
                if (B[u.first][u.second] == '#')
                    u = v;
                U.push_back(u);
            }
            if (!dist.contains(U) || d + 1 < dist[U]) {
                dist[U] = d + 1;
                Q.emplace(d + 1 + Estimate(U, best), U);
            }
        }
    }
    assert(false);
    return -1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    vector<string> B;
    string str;
    ll res = 1;
    while (getline(cin, str))
        if (str.empty()) {
            res *= Solve(B, solveBack(B));
            B.clear();
            cout << "Solved!" << endl;
        } else B.push_back(str);
    res *= Solve(B, solveBack(B));
    cout << "Solved!" << endl;
    cout << res << "\n";
    return 0;
}
