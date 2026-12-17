#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;
using ld = long double;

constexpr ld eps = 1e-9l;

struct pos {
    vector<int> ids;
    vector<ii> params;
};

map<string, int> M;

int getId(const string& s) {
    auto it = M.find(s);
    if (it != M.end())
        return it->second;
    int sz = M.size();
    M.emplace(s, sz);
    cout << "s = " << s << ", id = " << sz << endl;
    return sz;
}

ii parsePair(string s) {
    for (auto& ch : s)
        if (ch == ',')
            ch = ' ';
    stringstream ss(s);
    int a, b;
    ss >> a >> b;
    return {a, b};
}

void Subtract(vector<vector<ld>>& B, int col, int r1, int r2) {
    ld mult = B[r2][col] / B[r1][col];
    for (int j = col; j < B[r2].size(); j++)
        B[r2][j] -= mult * B[r1][j];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    vector<pos> seq;
    string s;
    while (cin >> s) {
        string tmp;
        cin >> tmp;
        cin >> tmp;
        pos p;
        p.ids.push_back(getId(s));
        if (tmp == "at") {
            cin >> tmp;
            p.params.push_back(parsePair(tmp));
        } else if (tmp == "between") {
            string a;
            cin >> a;
            p.ids.push_back(getId(a));
            cin >> tmp;
            string b;
            cin >> b;
            p.ids.push_back(getId(b));
        } else {
            ii add = parsePair(tmp);
            p.params.push_back(add);
            cin >> tmp;
            cin >> tmp;
            p.ids.push_back(getId(tmp));
        }
        seq.push_back(p);
    }
    int lst = 2 * M.size();
    vector B(2 * seq.size(), vector<ld>(lst + 1));
    for (int i = 0; i < seq.size(); i++) {
        auto& p = seq[i];
        if (p.ids.size() == 1) {
            B[2 * i][2 * p.ids[0]] = 1;
            B[2 * i][lst] = p.params[0].first;
            B[2 * i + 1][2 * p.ids[0] + 1] = 1;
            B[2 * i + 1][lst] = p.params[0].second;
        } else if (p.ids.size() == 2) {
            B[2 * i][2 * p.ids[0]] = 1;
            B[2 * i][2 * p.ids[1]] = -1;
            B[2 * i][lst] = p.params[0].first;
            B[2 * i + 1][2 * p.ids[0] + 1] = 1;
            B[2 * i + 1][2 * p.ids[1] + 1] = -1;
            B[2 * i + 1][lst] = p.params[0].second;
        } else {
            B[2 * i][2 * p.ids[0]] = 2;
            B[2 * i][2 * p.ids[1]] = -1;
            B[2 * i][2 * p.ids[2]] = -1;
            B[2 * i + 1][2 * p.ids[0] + 1] = 2;
            B[2 * i + 1][2 * p.ids[1] + 1] = -1;
            B[2 * i + 1][2 * p.ids[2] + 1] = -1;
        }
    }
    int r = 0, c = 0;
    vector col(B.size(), lst);
    while (r < B.size() && c < lst) {
       /* cout << "r = " << r << ", c = " << c << endl;
        for (int i = 0; i < B.size(); i++)
            for (int j = 0; j < B[i].size(); j++)
                cout << B[i][j] << (j + 1 < B[i].size() ? ' ' : '\n');*/
        int r1 = r;
        while (r1 < B.size() && fabs(B[r1][c]) < eps)
            ++r1;
        if (r1 >= B.size()) {
            ++c;
            continue;
        }
        swap(B[r1], B[r]);
        for (int i = r + 1; i < B.size(); i++)
            Subtract(B, c, r, i);
        col[r] = c;
        ++r; ++c;
    }
    for (int i = r; i < B.size(); i++)
        if (fabs(B[i][lst]) >= eps) {
            cout << "fails lst " << i << endl;
            return 0;
        }
    vector<ld> res(lst);
    for (int i = r - 1; i >= 0; i--) {
        ld cur = B[i][lst];
        for (int j = lst - 1; j > col[i]; j--)
            cur -= res[j] * B[i][j];
        res[col[i]] = cur / B[i][col[i]];
    }
    cout << res[2 * getId("X")] << "," << res[2 * getId("X") + 1] << endl;
    return 0;
}
