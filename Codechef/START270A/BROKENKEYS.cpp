#include <bits/stdc++.h>
using namespace std;

constexpr int Maxl = 26;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<bool> good(Maxl);
        string s;
        cin >> s;
        for (int i = 0, j; i < s.length(); i = j) {
            j = i;
            while (j < s.length() && s[i] == s[j])
                ++j;
            if ((j - i) % 2)
                good[s[i] - 'a'] = true;
        }
        for (int i = 0; i < Maxl; i++)
            if (!good[i])
                cout << static_cast<char>('a' + i);
        cout << "\n";
    }
    return 0;
}
