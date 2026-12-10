#include <bits/stdc++.h>
using namespace std;

using ll = long long;

char Solve(ll ind, const string& s, ll from) {
    ll len = s.length();
    while (len <= ind) {
        if (ind < len + from) {
            ll my = from - 1 - (ind - len);
            return s[my + from - 1];
        }
        len += from++;
    }
    assert(false);
    return -1;
}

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
    ll i;
    for (i = 1; s.length() < 30000000; i++) {
        string cp = s.substr(i - 1, i);
        ranges::reverse(cp);
        s += cp;
    }
    for (int z = 0; z < len; z++)
        cout << Solve(100000000000000ll + st - 1 + z, s, i);
    cout << "\n";
    return 0;
}
