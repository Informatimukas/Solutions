#include <bits/stdc++.h>
using namespace std;

using ii = pair<int, int>;
using ll = long long;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("input.txt", "r", stdin);
    int num;
    map<int, int> M;
    while (cin >> num)
        M[num]++;
    vector<ii> seq;
    for (auto& [key, val] : M)
        seq.emplace_back(val, key);
    ranges::sort(seq, greater());
    cout << static_cast<ll>(seq[0].second) * seq[1].second * seq[2].second << "\n";
    return 0;
}
