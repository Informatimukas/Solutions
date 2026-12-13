#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ii = pair<int, int>;

const vector dx = {-1, 0, 1, 0};
const vector dy = {0, -1, 0, 1};
constexpr int Inf = 1000000000;

int Solve(const vector<string>& B) {
    queue<ii> Q;
    vector dist(B.size(), vector(B[0].length(), Inf));
    for (int i = 0; i < B.size(); i++)
        for (int j = 0; j < B[i].length(); j++)
            if (B[i][j] == '@') {
                Q.emplace(i, j);
                dist[i][j] = 0;
            }
    int res = 0;
    while (!Q.empty()) {
        ii v = Q.front();
        Q.pop();
        if (B[v.first][v.second] == 'S') {
            res += dist[v.first][v.second];
            continue;
        }
        for (int d = 0; d < dx.size(); d++) {
            ii u = {v.first + dx[d], v.second + dy[d]};
            if (B[u.first][u.second] != '#' &&
                dist[v.first][v.second] + 1 < dist[u.first][u.second]) {
                dist[u.first][u.second] = dist[v.first][v.second] + 1;
                Q.push(u);
            }
        }
    }
    return res;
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
            res *= Solve(B);
            B.clear();
        } else B.push_back(str);
    res *= Solve(B);
    cout << res << "\n";
    return 0;
}
