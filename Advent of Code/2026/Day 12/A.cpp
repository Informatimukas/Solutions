#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;
using ll = long long;
using ci = pair<char, int>;

constexpr ll Inf = 4000000000000000000ll;
constexpr int Maxd = 19;
const vector dx = {-1, 0, 0, 1};
const vector dy = {0, -1, 1, 0};
const vector<ii> cells = {{0, Maxd / 2}, {Maxd / 2, 0},
 {Maxd / 2, Maxd - 1}, {Maxd - 1, Maxd / 2}};

struct boards {
    vector<string> R;
    vector<string> B;
};

using Cell = array<array<ll, 4>, 4>;
using Position = array<int, 3>;
using llPos = pair<ll, Position>;

map<char, boards> M;
map<ci, Cell> res;

bool deadCell(const Cell& c) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (c[i][j] < Inf)
                return false;
    return true;
}

vector<vector<vector<ll>>> Solve(const vector<vector<Cell>>& B, Position v) {
    vector dist(Maxd, vector(Maxd, vector(4, Inf)));
    dist[v[0]][v[1]][v[2]] = 0;
    priority_queue<llPos, vector<llPos>, greater<>> Q;
    Q.emplace(0, v);
    while (!Q.empty()) {
        auto d = Q.top().first;
        v = Q.top().second;
        Q.pop();
        if (dist[v[0]][v[1]][v[2]] != d)
            continue;
        for (int z = 0; z < 4; z++) {
            Position u = {v[0], v[1], z};
            auto cand = d + B[v[0]][v[1]][v[2]][z];
            if (cand < dist[u[0]][u[1]][u[2]]) {
                dist[u[0]][u[1]][u[2]] = cand;
                Q.emplace(cand, u);
            }
        }
        Position u = {v[0] + dx[v[2]], v[1] + dy[v[2]], 3 - v[2]};
        auto cand = d + 1;
        if (0 <= u[0] && u[0] < Maxd && 0 <= u[1] && u[1] < Maxd &&
            !deadCell(B[u[0]][u[1]]) &&
            d + 1 < dist[u[0]][u[1]][u[2]]) {
                dist[u[0]][u[1]][u[2]] = cand;
                Q.emplace(cand, u);
        }
    }
    return dist;
}

Cell getRes(char key, int lvl) {
    auto it = res.find({key, lvl});
    if (it != res.end())
        return it->second;
    vector B(Maxd, vector<Cell>(Maxd));
    if (lvl == 0) {
        auto& board = M[key].B;
        for (int i = 0; i < Maxd; i++)
            for (int j = 0; j < Maxd; j++) {
                ll val = board[i][j] == '#' ? Inf : 0;
                for (int r = 0; r < 4; r++)
                    for (int c = 0; c < 4; c++)
                        B[i][j][r][c] = val;
            }
    } else {
        auto& board = M[key].R;
        for (int i = 0; i < Maxd; i++)
            for (int j = 0; j < Maxd; j++) {
                B[i][j] = getRes(board[i][j], lvl - 1);
              /*  cout << "i = " << i << ", j = " << j << " requested " << board[i][j] << endl;
                for (int r = 0; r < 4; r++) {
                    for (int c = 0; c < 4; c++)
                        cout << " " << B[i][j][r][c];
                    cout << endl;
                }*/
            }
    }
    Cell C;
    for (int i = 0; i < cells.size(); i++) {
        auto got = Solve(B, {cells[i].first, cells[i].second, i});
        for (int j = 0; j < cells.size(); j++)
            C[i][j] = i == j ? Inf : got[cells[j].first][cells[j].second][j];
    }
    res.insert({{key, lvl}, C});
    return C;
}

string parseName(string s) {
    for (auto& ch : s)
        if (ch == '"')
            ch = ' ';
    stringstream ss(s);
    string nam;
    ss >> nam;
    return nam;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    string s;
    while (cin >> s) {
        cin >> s;
        string key = parseName(s);
        boards b;
        for (int i = 0; i < Maxd; i++) {
            cin >> s;
            b.R.push_back(s);
        }
        for (int i = 0; i < Maxd; i++) {
            cin >> s;
            b.B.push_back(s);
        }
        M.emplace(key[0], b);
    }
    cout << getRes('T', 9)[1][2] << endl;
    return 0;
}
