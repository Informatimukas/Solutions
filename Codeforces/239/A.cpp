#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int y, k, n;
    cin >> y >> k >> n;
    bool pr = false;
    for (int s = k; s <= n; s += k)
        if (s > y) {
            if (pr)
                cout << " ";
            else pr = true;
            cout << s - y;
        }
    if (!pr)
        cout << "-1";
    cout << "\n";
    return 0;
}
