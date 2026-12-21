#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll Solve(const vector<int>& seq, set<int>& rows, const vector<string>& S, ll mult) {
    if (seq.size() == (1 << rows.size())) {
        ll res = mult;
        for (int i = 2; i <= rows.size(); i++)
            res *= i;
        return res;
    }
    int lef = max(0, (1 << rows.size() - 1));
    int rig = min(static_cast<int>(seq.size()) - 1, (1 << rows.size()) - 1);
    int nd = lef <= rig ? rig - lef + 1 : 0;
    if (nd == 0) {
        vector<int> rinds;
        for (auto r : rows) {
            bool ok = true;
            for (auto ind : seq)
                if (S[r][ind] == '1') {
                    ok = false;
                    break;
                }
            if (ok)
                rinds.push_back(r);
        }
        if (rinds.empty())
            return 0;
        rows.erase(rinds.back());
        return Solve(seq, rows, S, mult * static_cast<ll>(rinds.size()));
    }
    vector<int> rinds;
    for (auto r : rows) {
        int cnt = 0;\
        for (auto ind : seq)
            if (S[r][ind] == '1')
                ++cnt;
        if (cnt == nd)
            rinds.push_back(r);
    }
    if (rinds.empty())
        return 0;
    vector<int> nseq;
    for (auto ind : seq)
        if (S[rinds.back()][ind] == '1')
            nseq.push_back(ind);
    rows.erase(rinds.back());
    return Solve(nseq, rows, S, mult * static_cast<ll>(rinds.size()));
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<string> S;
        set<int> rows;
        int r = 0;
        int cur = n;
        while (cur > 0) {
            rows.insert(r++);
            string s;
            cin >> s;
            s += '0';
            S.push_back(s);
            cur /= 2;
        }
        set<int> has;
        for (int i = 0; i <= n; i++) {
            int val = 0;
            for (int j = 0; j < S.size(); j++)
                val |= (S[j][i] - '0') << j;
            has.insert(val);
        }
        if (has.size() < n + 1) {
            cout << "0\n";
            continue;
        }
        vector<int> seq(n + 1);
        iota(seq.begin(), seq.end(), 0);
        cout << Solve(seq, rows, S, 1) << "\n";
    }
    return 0;
}
