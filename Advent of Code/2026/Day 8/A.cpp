#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    string tmp;
    string s;
    int st, len;
    cin >> tmp >> s;
    cin >> tmp >> tmp >> st;
    cin >> tmp >> tmp >> len;
    for (int i = 1; s.length() < st + len; i++) {
        string cp = s.substr(i - 1, i);
        ranges::reverse(cp);
        s += cp;
    }
    cout << s.substr(st - 1, len) << "\n";
    return 0;
}
