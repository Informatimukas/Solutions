#include <bits/stdc++.h>
using namespace std;

constexpr int Inf = 1000000000;
constexpr int Maxn = 200005;

vector<int> has(Maxn);

void Solve(int lst, int one, int need, vector<int>& res) {
    if (need == 0) {
        res.push_back(one);
        for (int i = 2; i <= lst; i++)
            res.push_back(i);
        return;
    }
    for (int i = 2; ; i++)
        if (has[i] >= need) {
            need -= (has[i - 1] + 1);
            Solve(i - 1, i, need, res);
            res.push_back(one);
            for (int j = i + 1; j <= lst; j++)
                res.push_back(j);
            break;
        }
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    has[1] = 0;
    for (int i = 2; i < Maxn; i++)
        has[i] = min(Inf, 2 * has[i - 1] + 1);
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        if (has[n] < k) {
            cout << "-1\n";
            continue;
        }
        vector<int> res;
        Solve(n, 1, k, res);
        for (int i = 0; i < res.size(); i++)
            cout << res[i] << (i + 1 < res.size() ? ' ' : '\n');
    }
    return 0;
}
