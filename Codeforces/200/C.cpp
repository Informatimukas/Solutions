#include <bits/stdc++.h>
using namespace std;

const string berlandName = "BERLAND";

struct team {
    string name;
    int played{};
    int points{};
    int scored{};
    int conceded{};
};

bool Better(const team& a, const team& b) {
    if (a.points != b.points)
        return a.points > b.points;
}

void Solve(map<string, team>& M, team& berland, team& other) {

}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    map<string, team> M;
    for (int z = 0; z < 5; z++) {
        string a, b;
        cin >> a >> b;
        string scores;
        cin >> scores;
        scores[scores.find(':')] = ' ';
        stringstream ss(scores);
        int scorea, scoreb;
        ss >> scorea >> scoreb;
        M[a].name = a;
        M[a].played++;
        M[a].scored += scorea;
        M[a].conceded += scoreb;
        M[b].name = b;
        M[b].played++;
        M[b].scored += scoreb;
        M[b].conceded += scorea;
        if (scorea == scoreb) {
            M[a].points++;
            M[b].points++;
        } else if (scorea > scoreb)
            M[a].points += 3;
        else M[b].points += 3;
    }
    for (auto& [key, t] : M)
        if (t.name != berlandName)
            Solve(M, M[berlandName], t);
    return 0;
}
