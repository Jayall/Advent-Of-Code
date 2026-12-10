#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vs = vector<string>;

#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

bool readLine(string &line, istream &in = cin) {
    if (!getline(in, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

vs split(const string &s, char delim) {
    vs res;
    string cur;
    for (char c : s) {
        if (c == delim) {
            res.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    res.push_back(cur);
    return res;
}

vs split(const string &s, const string &delim) {
    vs res;
    if (delim.empty()) return {s};
    size_t start = 0, pos;
    while ((pos = s.find(delim, start)) != string::npos) {
        res.push_back(s.substr(start, pos - start));
        start = pos + delim.size();
    }
    res.push_back(s.substr(start));
    return res;
}

void solve2();
void solve();

int main() {
#ifndef ONLINE_JUDGE
    if (!freopen("input.txt", "r", stdin)) {
        cerr << "Could not open input.txt\n";
        return 1;
    }
#endif

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

#ifndef BONUS
    solve();
#else
    solve2();
#endif
    return 0;
}

/* SOLVE FUNCTIONS */

void solve() {
    vs mp;
    string s;
    while (readLine(s))
        mp.push_back(s);

    // for (string t: mp)
    //     cout << t << "\n";

    int n = mp.size(), ans = 0;
    for (int sz = 2; sz <= n; ++sz) {
        for (int i = 0; i + sz <= n; ++i) {
            for (int j = 0; j + sz <= n; ++j) {
                bool ok = true;
                ok &= mp[i][j] == '#';
                ok &= mp[i + sz - 1][j] == '#';
                ok &= mp[i][j + sz - 1] == '#';
                ok &= mp[i + sz - 1][j + sz - 1] == '#';
                ans += ok;
            }
        }
    }
    cout << ans << "\n";
}

void solve2() {
    vs mp;
    string s;
    while (readLine(s)) mp.push_back(s);

    int n = mp.size();
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int a = 1; a < n; a++) {
                for (int b = 0; b < n; b++) {
                    bool ok = true;
                    ok &= mp[i][j] == '#';
                    if (ok) {
                        int i1 = i + a, j1 = j + b;
                        int i2 = i + a - b, j2 = j + a + b;
                        int i3 = i - b, j3 = j + a;
                        if (i1 < 0 || i1 >= n || j1 < 0 || j1 >= n || mp[i1][j1] != '#') ok = false;
                        if (i2 < 0 || i2 >= n || j2 < 0 || j2 >= n || mp[i2][j2] != '#') ok = false;
                        if (i3 < 0 || i3 >= n || j3 < 0 || j3 >= n || mp[i3][j3] != '#') ok = false;
                    }
                    ans += ok;
                }
            }
        }
    }
    cout << ans << "\n";
}