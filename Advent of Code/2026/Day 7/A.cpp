#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

map<string, ii> M;
map<string, vector<string>> neigh;
map<string, ii> upd;

ii Solve(const string& s) {
    auto it = M.find(s);
    if (it != M.end())
        return it->second;
    auto& V = neigh[s];
    if (V.size() == 1) {
        auto got = Solve(V[0]);
        got.first += upd[s].first;
        got.second += upd[s].second;
        return M[s] = got;
    }
    auto got1 = Solve(V[0]);
    auto got2 = Solve(V[1]);
    return M[s] = {(got1.first + got2.first) / 2, (got1.second + got2.second) / 2};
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
            neigh[s] = {a, b};
        } else {
            upd[s] = parsePair(tmp);
            cin >> tmp;
            cin >> tmp;
            neigh[s] = {tmp};
        }
    }
    auto res = Solve("SHOVEL");
    cout << res.first << "," << res.second << "\n";
    return 0;
}
