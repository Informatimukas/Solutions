#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int Mult6(int num) { return num * 6; }

int Change19(int num) {
    string s = to_string(num);
    for (auto& ch : s)
        if (ch == '1')
            ch = '9';
    return stoi(s);
}

int Add9(int num) { return num * 10 + 9; }

int Add3(int num) { return num * 10 + 3; }

int Change04(int num) {
    string s = to_string(num);
    for (auto& ch : s)
        if (ch == '0')
            ch = '4';
    return stoi(s);
}

int Oct(int num) {
    if (num == 0)
        return 0;
    return Oct(num / 8) * 10 + num % 8;
}

int Bksp(int num) { return num / 10; }

int Div3(int num) { return num / 3; }

int Mult5(int num) { return num * 5; }

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    vector F = {Mult6, Change19, Add9, Add3, Change04, Oct, Bksp, Div3, Mult5};
    map<int, int> D = {{0, 0}};
    queue<int> Q;
    Q.push(0);
    ll sum = 0;
    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();
        int d = D[v];
        sum += v;
        if (d >= 3)
            continue;
        for (auto f : F) {
            int u = f(v);
            if (!D.contains(u)) {
                D.emplace(u, d + 1);
                Q.push(u);
            }
        }
    }
    cout << sum << "\n";
    return 0;
}
