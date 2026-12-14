#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using llll = pair<ll, ll>;

struct pos {
    function<ll(ll)> f, invf;
    function<bool(ll)> con;
};

pos parseString(const string& s) {
    stringstream ss(s);
    string tmp;
    ss >> tmp >> tmp;
    string a, b, c;
    ss >> a >> b >> c;
    pos res;
    res.f = b == "+" ? function([c](ll x) { return x + stoll(c); }) :
        function([a](ll x) { return stoll(a) - x; });
    res.invf = b == "+" ? function([c](ll x) { return x - stoll(c); }) :
        function([a](ll x) { return stoll(a) - x; });
    if (ss >> tmp) {
        ss >> a >> b >> c;
        res.con = b == "<" ? function([c](ll x) { return x < stoll(c); }) :
            function([c](ll x) { return x > stoll(c); });
    } else res.con = function([](ll) { return true; });
    return res;
}

optional<llll> Solve(ll lef, ll rig, function<bool(ll)> f) {
    if (!f(lef) && !f(rig))
        return {};
    if (f(lef) && f(rig))
        return {{lef, rig}};
    ll L = lef, R = rig;
    while (L <= R) {
        ll mid = (L + R) / 2;
        if (f(lef) == f(mid))
            L = mid + 1;
        else R = mid - 1;
    }
    if (f(lef))
        return {{lef, L - 1}};
    return {{L, rig}};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    vector<pos> seq;
    string str;
    while (getline(cin, str))
        seq.push_back(parseString(str));
    vector<llll> S = {{2026, 2026}};
    int pnt = 0;
    for (auto p : seq | views::reverse) {
        vector<llll> nS;
        for (auto x : S) {
            auto got = Solve(x.first, x.second, [p](ll x) {
                return !p.con(x);
            });
            if (got)
                nS.push_back(*got);
            llll oth = {p.invf(x.first), p.invf(x.second)};
            if (oth.first > oth.second)
                swap(oth.first, oth.second);
            got = Solve(oth.first, oth.second, p.con);
            if (got)
                nS.push_back(*got);
        }
        ranges::sort(nS);
        S.clear();
        for (auto& [fir, sec] : nS)
            if (S.empty() || S.back().second + 1 < fir)
                S.emplace_back(fir, sec);
            else S.back().second = max(S.back().second, sec);
        cout << ++pnt << endl;
    }
    ll res = 0;
    for (auto& [fir, sec] : S)
        res += sec - fir + 1;
    cout << res << "\n";
    return 0;
}
