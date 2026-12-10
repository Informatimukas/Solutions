#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        string s;
        cin >> s;
        array<int, 2> cnt{};
        for (int i = 0; i < s.length(); i++)
            if (s[i] == '1')
                if (s[(i + 1) % s.length()] == '1')
                    cnt[1 - i % 2]++;
                else cnt[i % 2]++;
        cout << cnt[0] << " " << cnt[1] << "\n";
    }
    return 0;
}
