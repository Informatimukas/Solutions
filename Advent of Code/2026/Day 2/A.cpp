#include <bits/stdc++.h>
using namespace std;

const string cols = "roygbv";

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    int cur = 0;
    int res = 0;
    string s;
    cin >> s;
    for (auto ch : s) {
        int nxt = cols.find(ch);
        if (cur == nxt)
            res += cols.length();
        else {
            res += (nxt - cur + static_cast<int>(cols.length())) % cols.length();
            cur = nxt;
        }
    }
    cout << res << "\n";
    return 0;
}
