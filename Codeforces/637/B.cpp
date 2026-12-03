#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<string> B(n);
    for (auto& s : B)
        cin >> s;
    set<string> was;
    for (auto& s : B | views::reverse)
        if (!was.contains(s)) {
            cout << s << "\n";
            was.insert(s);
        }
    return 0;
}
