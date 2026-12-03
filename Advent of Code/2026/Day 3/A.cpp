#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    string s;
    vector<string> B;
    while (cin >> s)
        B.push_back(s);
    int res = 0;
    for (int d = 1; d <= B.size() && d <= B[0].size(); d++)
        for (int i = 0; i + d < B.size(); i++)
            for (int j = 0; j + d < B[0].size(); j++)
                if (B[i][j] == '#' && B[i][j + d] == '#' &&
                    B[i + d][j] == '#' && B[i + d][j + d] == '#')
                    ++res;
    cout << res << "\n";
    return 0;
}
