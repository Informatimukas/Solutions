#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<char> V;
    string s;
    cin >> s;
    int res = 0;
    for (auto ch : s)
        if (V.empty() || V.back() != ch)
            V.push_back(ch);
        else {
            ++res;
            V.pop_back();
        }
    cout << (res % 2 ? "Yes" : "No") << "\n";
    return 0;
}
