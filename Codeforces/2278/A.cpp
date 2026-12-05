#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        string p, q;
        cin >> p >> q;
        map<char, int> M;
        for (auto x : p)
            M[x]++;
        for (auto x : q)
            M[x]--;
        set S = {'s', 'i', 'x'};
        bool ok = true;
        for (auto& [key, val] : M)
            if (val != 0 && !S.contains(key))
                ok = false;
            else if (val == 1)
                S.erase(key);
        if (!S.empty())
            ok = false;
        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
