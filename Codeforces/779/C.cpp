#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    vector<int> b(n);
    for (auto& x : a)
        cin >> x;
    for (auto& x : b)
        cin >> x;
    vector<int> seq;
    int res = 0;
    for (int i = 0; i < n; i++) {
        res += b[i];
        seq.push_back(a[i] - b[i]);
    }
    ranges::sort(seq);
    for (int i = 0; i < k; i++)
        res += seq[i];
    int pnt = k;
    while (pnt < seq.size() && seq[pnt] < 0)
        res += seq[pnt++];
    cout << res << "\n";
    return 0;
}
