#include <bits/stdc++.h>
using namespace std;

const string allowed = "roygbv";

int Solve(string s) {
    for (auto& ch : s)
        if (allowed.find(ch) == string::npos)
            ch = '?';
    for (int i = 1; i < s.length(); i++) {
        string need(i, '?');
        bool bad = false;
        for (int j = 0; j < s.length(); j++)
            if (s[j] != '?')
                if (need[j % i] == '?')
                    need[j % i] = s[j];
                else if (need[j % i] != s[j]) {
                    bad = true;
                    break;
                }
        if (!bad)
            return i;
    }
    return s.length();
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    int res = 0;
    string tot, s;
    while (cin >> s)
        tot += s;
    cout << Solve(tot) << "\n";
    return 0;
}
