#include <bits/stdc++.h>
using namespace std;

const string cols = "roygbv";

int Replay(const string& s, const vector<int>& seq) {
    int res = 0, cur = 0;
    for (auto ch : s) {
        int nxt = cols.find(ch);
        if (cur == nxt)
            res += cols.length();
        else {
            res += (nxt - cur + static_cast<int>(cols.length())) % cols.length();
            cur = nxt;
        }
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    string s;
    cin >> s;
    int res = 0;
    vector<int> seq(cols.length());
    iota(seq.begin(), seq.end(), 0);
    do {
        ranges::sort(s, {}, [&](auto&& x) { return seq[cols.find(x)]; });
        res = max(res, Replay(s, seq));
    } while (ranges::next_permutation(seq).found);
    cout << res << "\n";
    return 0;
}
