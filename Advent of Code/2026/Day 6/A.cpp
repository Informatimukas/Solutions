#include <bits/stdc++.h>
using namespace std;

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
    cout << seq[i][seq[i].size() / 2] << "\n";
    return 0;
}
