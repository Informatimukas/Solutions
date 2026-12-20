#include <bits/stdc++.h>
using namespace std;

using ll = long long;

constexpr int Maxn = 300005;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> mx(Maxn);
    for (int i = 2; i < Maxn; i++)
        if (mx[i] == 0)
            for (int j = i; j < Maxn; j += i)
                mx[j] = i;
    int T;
    cin >> T;
    while (T--) {
        int n, x;
        cin >> n >> x;
        vector<int> seq;
        while (x > 1) {
            int d = mx[x];
            while (x % d == 0)
                x /= d;
            seq.push_back(d);
        }
        vector<ll> res(seq.size());
        while (n--) {
            int a;
            cin >> a;
            for (int i = 0; i < seq.size(); i++)
                if (a % seq[i] == 0)
                    res[i] += a;
        }
        cout << (res.empty() ? 0 : *ranges::max_element(res)) << "\n";
    }
    return 0;
}
