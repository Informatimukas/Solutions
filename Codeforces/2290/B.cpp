#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        s = "B" + s;
        int res = 0;
        for (int i = 1; i < s.length(); i++)
            res += s[i - 1] == s[i];
        cout << res << "\n";
    }
    return 0;
}
