#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;
using sii = pair<string, ii>;
using ss = pair<string, string>;

ii operator+(const ii& a, const ii& b) {
    return {a.first + b.first, a.second + b.second};
}

ii operator-(const ii& p) {
    return {-p.first, -p.second};
}

ii operator-(const ii& a, const ii& b) {
    return a + (-b);
}

ii operator*(int a, const ii& p) {
    return {a * p.first, a * p.second};
}

ii operator/(const ii& a, int p) {
    return {a.first / p, a.second / p};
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    map<string, vector<sii>> neigh;
    vector<array<string, 3>> mids;
    map<ss, vector<string>> midneighs;
    map<string, vector<int>> my;
    map<string, ii> dist;
    queue<string> Q;
    set<ss> edge;
    string s;
    while (cin >> s) {
        string tmp;
        cin >> tmp;
        cin >> tmp;
        if (tmp == "at") {
            cin >> tmp;
            dist[s] = parsePair(tmp);
            Q.push(s);
        } else if (tmp == "between") {
            string a;
            cin >> a;
            cin >> tmp;
            string b;
            cin >> b;
            my[a].push_back(mids.size());
            my[b].push_back(mids.size());
            my[s].push_back(mids.size());
            midneighs[{a, b}].push_back(s);
            midneighs[{b, a}].push_back(s);
            mids.push_back({a, s, b});
        } else {
            ii add = parsePair(tmp);
            cin >> tmp;
            cin >> tmp;
            neigh[s].emplace_back(tmp, -add);
            neigh[tmp].emplace_back(s, add);
            edge.emplace(s, tmp);
            edge.emplace(tmp, s);
        }
    }
    for (auto& [key, V] : midneighs) {
        auto lst = V[0];
        for (int i = 1; i < V.size(); i++) {
            neigh[lst].emplace_back(V[i], ii{0, 0});
            neigh[V[i]].emplace_back(lst, ii{0, 0});
            cout << "matched " << lst << " " << V[i] << endl;
            lst = V[i];
        }
    }
    while (!Q.empty()) {
        auto v = Q.front();
        cout << v << ": " << dist[v].first << "," << dist[v].second << endl;
        Q.pop();
        if (v == "X") {
            cout << dist[v].first << "," << dist[v].second << "\n";
            return 0;
        }
        for (auto& [u, add] : neigh[v])
            if (!dist.contains(u)) {
                dist[u] = dist[v] + add;
                Q.push(u);
            }
        for (auto ind : my[v])
            if (dist.contains(mids[ind][0]) && dist.contains(mids[ind][1]) &&
                !dist.contains(mids[ind][2])) {
                dist[mids[ind][2]] = 2 * dist[mids[ind][1]] - dist[mids[ind][0]];
                Q.push(mids[ind][2]);
            } else if (dist.contains(mids[ind][2]) && dist.contains(mids[ind][1]) &&
                !dist.contains(mids[ind][0])) {
                dist[mids[ind][0]] = 2 * dist[mids[ind][1]] - dist[mids[ind][2]];
                Q.push(mids[ind][0]);
            } else if (dist.contains(mids[ind][0]) && dist.contains(mids[ind][2]) &&
                !dist.contains(mids[ind][1])) {
                dist[mids[ind][1]] = (dist[mids[ind][0]] + dist[mids[ind][2]]) / 2;
                Q.push(mids[ind][1]);
            }
    }
    for (auto& V : mids) {
        int cnt = 0;
        for (auto x : V)
            cnt += dist.contains(x);
        cout << cnt << endl;
        if (cnt == 1) {
            vector<string> tmp;
            for (auto x : V)
                if (!dist.contains(x))
                    tmp.push_back(x);
            if (edge.contains({tmp[0], tmp[1]})) {
                cout <<"found!" << endl;
            }
        }
    }
    cout << ":(\n";
    return 0;
}
