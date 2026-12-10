#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll k;
    cin >> n >> k;
    deque<int> a(n);
    for (auto& x : a)
        cin >> x;
    k = min(k, static_cast<ll>(n));
    int win = 0;
    while (win < k)
        if (a[0] < a[1]) {
            a.push_back(a[0]);
            a.pop_front();
            win = 1;
        } else {
            int st = a.front();
            a.pop_front();
            int oth = a.front();
            a.pop_front();
            a.push_back(oth);
            a.push_front(st);
            ++win;
        }
    cout << a.front() << "\n";
    return 0;
}
