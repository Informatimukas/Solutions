#include <bits/stdc++.h>
using namespace std;

constexpr int mod = 5;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int pw = 0;
    for (auto ch : s)
        pw = (pw * 10 + ch - '0') % (mod - 1);
    vector nums = {0, 1, 1, 1, 1};
    while (pw--)
        for (int i = 1; i < nums.size(); i++)
            nums[i] = nums[i] * i % mod;
    int res = 0;
    for (auto x : nums)
        res = (res + x) % mod;
    cout << res << "\n";
    return 0;
}
