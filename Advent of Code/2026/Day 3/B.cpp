#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;

void Insert(set<vector<ii>>& S, vector<ii> seq) {
    ranges::sort(seq);
    S.insert(seq);
}

void Check(const vector<string>& B, int r, int c, vector<ii>& seq) {
    if (0 <= r && r < B.size() && 0 <= c && c < B[0].size() && B[r][c] == '#')
        seq.emplace_back(r, c);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    string s;
    vector<string> B;
    while (cin >> s)
        B.push_back(s);
    set<vector<ii>> S;
    int n = B.size(), m = B[0].length();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            for (int a = 0; a <= n; a++)
                for (int b = 1; b <= m; b++) {
                    vector<ii> seq;
                    Check(B, i, j, seq);
                    Check(B, i + a, j + b, seq);
                    Check(B, i + a + b, j + b - a, seq);
                    Check(B, i + b, j - a, seq);
                    if (seq.size() >= 4)
                        Insert(S, seq);
                }
    cout << S.size() << "\n";
    return 0;
}
