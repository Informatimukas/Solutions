#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ff = pair<function<bool(ll)>, function<ll(ll)>>;

ff parseString(const string& s) {
    stringstream ss(s);
    string tmp;
    ss >> tmp >> tmp;
    string a, b, c;
    ss >> a >> b >> c;
    auto f2 = b == "+" ? function([c](ll x) { return x + stoll(c); }) :
        function([a](ll x) { return stoll(a) - x; });
    function<bool(ll)> f1;
    if (ss >> tmp) {
        ss >> a >> b >> c;
        f1 = b == "<" ? function([c](ll x) { return x < stoll(c); }) :
            function([c](ll x) { return x > stoll(c); });
    } else f1 = function([](ll) { return true; });
    return {f1, f2};
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    vector<ff> seq;
    string str;
    while (getline(cin, str))
        seq.push_back(parseString(str));
    ll cur = 2026;
    for (const auto& F : seq)
        if (F.first(cur))
            cur = F.second(cur);
    cout << cur << "\n";
    return 0;
}
