#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a)
        cin >> x;
    vector<int> seq;
    for (int i = 0; i < n; i++) {
        int ni = (i + 1) % n;
        if (a[i] > a[ni])
            seq.push_back(i + 1);
    }
    if (seq.size() > 1)
        cout << "-1\n";
    else if (seq.empty())
        cout << "0\n";
    else cout << n - seq[0] << "\n";
    return 0;
}
