#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using llll = pair<ll, ll>;

optional<ll> Check(const vector<llll>& seq, ll x, int n) {
    set<ll> was;
    for (auto& [a, b]: seq) {
        ll val = a * x + b;
        if (was.contains(val))
            return {};
        was.insert(val);
    }
    if (*was.rbegin() - *was.begin() == n - 1)
        return 1 - *was.begin();
    return {};
}

void Solve(int n, const vector<int>& b) {
    llll p;
    vector<llll> seq;
    seq.push_back(p);
    llll st = {1, 0};
    p.first++;
    seq.push_back(p);
    for (auto x : b) {
        if (x < 2 - 3 * n || x > 3 * n - 2) {
            cout << "-1\n";
            return;
        }
        st.second += x;
        p.first += st.first;
        p.second += st.second;
        seq.push_back(p);
    }
    for (ll x = 1 - n; x <= n - 1; x++) {
        ll num = p.first * x + p.second;
        if (num < -(n - 1) || num > n - 1)
            continue;
        auto got = Check(seq, x, n);
        if (!got)
            continue;
        bool pr = false;
        for (auto& [a, b] : seq) {
            ll val = a * x + b + *got;
            if (pr) cout << " ";
            else pr = true;
            cout << val;
        }
        cout << "\n";
        return;
    }
    cout << "-1\n";
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        for (int i = 0; i < n; i++) {
            int tmp;
            cin >> tmp;
        }
        vector<int> b(n - 2);
        for (auto& x : b)
            cin >> x;
        Solve(n, b);
    }
    return 0;
}
