#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, B;
    cin >> n >> B;
    vector<int> a(n);
    int st = 0;
    vector<int> seq;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (st == 0 && i > 0)
            seq.push_back(abs(a[i] - a[i - 1]));
        st += a[i] % 2 ? 1 : -1;
    }
    ranges::sort(seq, greater());
    int res = 0;
    while (!seq.empty() && seq.back() <= B) {
        B -= seq.back();
        seq.pop_back();
        ++res;
    }
    cout << res << "\n";
    return 0;
}
