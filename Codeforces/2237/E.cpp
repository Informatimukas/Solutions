#include <bits/stdc++.h>
using namespace std;

bool Match(vector<int>& b, const vector<int>& seq) {
    for (auto x : seq)
        cout << x << " ";
    cout << endl;
    int i = 0;
    while (i < seq.size() && b[seq[i]] == -1)
        ++i;
    if (i >= seq.size()) {
        for (auto x : seq)
            b[x] = x;
        return true;
    }
    int j = 0;
    while (j < seq.size() && seq[j] != b[seq[i]])
        ++j;
    if (j >= seq.size())
        return false;
    cout << "i = " << i << ", j = " << j << endl;
    int delt = (j - i + seq.size()) % seq.size();
    for (int z = 0; z < seq.size(); z++) {
        int nz = (z + delt) % seq.size();
        if (b[seq[z]] != -1 && b[seq[z]] != seq[nz])
            return false;
        b[seq[z]] = seq[nz];
    }
    return true;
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
        vector<int> a(n + 1);
        vector<bool> tk(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        vector<int> b(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> b[i];
        bool ok = true;
        for (int i = 1; i <= n; i++) if (!tk[i]) {
            vector<int> seq;
            int num = i;
            while (!tk[num]) {
                seq.push_back(num);
                tk[num] = true;
                num = a[num];
            }
            if (!Match(b, seq)) {
                ok = false;
                break;
            }
        }
        if (ok) {
            cout << "YES\n";
            for (int i = 1; i <= n; i++)
                cout << b[i] << (i + 1 <= n ? ' ' : '\n');
        } else cout << "NO\n";
    }
    return 0;
}
