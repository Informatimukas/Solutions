#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

map<string, optional<ii>> M;
map<string, vector<vector<string>>> neigh;
map<string, vector<ii>> upd;

optional<ii> Solve(const string& s) {
    auto it = M.find(s);
    if (it != M.end())
        return it->second;
    int pnt = 0;
    for (int z = 0; z < neigh[s].size(); z++) {
        auto& V = neigh[s][z];
        if (V.size() == 1) {
            auto got = Solve(V[0]);
            if (!got) {
                ++pnt;
                continue;
            }
            got->first += upd[s][pnt].first;
            got->second += upd[s][pnt].second;
            return M[s] = got;
        }
        if (V.size() == 2) {
            auto got1 = Solve(V[0]);
            auto got2 = Solve(V[1]);
            if (!got1 || !got2)
                continue;
            return M[s] = {(got1->first + got2->first) / 2,
                (got1->second + got2->second) / 2};
        }
    }
    return M[s] = {};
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

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    string s;
    while (cin >> s) {
        string tmp;
        cin >> tmp;
        cin >> tmp;
        if (tmp == "at") {
            cin >> tmp;
            M[s] = parsePair(tmp);
        } else if (tmp == "between") {
            string a;
            cin >> a;
            cin >> tmp;
            string b;
            cin >> b;
            neigh[s].push_back({a, b});
        } else {
            upd[s].push_back(parsePair(tmp));
            cin >> tmp;
            cin >> tmp;
            neigh[s].push_back({tmp});
        }
    }
    auto res = Solve("X");
    if (!res) {
        cout << "nothing :(" << endl;
        return 0;
    }
    cout << res->first << "," << res->second << "\n";
    return 0;
}
