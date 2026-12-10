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

string trim(string const &s) {
    int n = s.size();
    int l = 0, r = n;
    while (l < n && isspace(s[l])) l++;
    while (r > 0 && isspace(s[r - 1])) r--;
    return s.substr(l, r - l);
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

void printMap(vs &mp) {
    for (string const &s: mp) {
        cout << s << "\n";
    }
}

bool isNum(string const &s) {
    int n = s.size();
    for (int i = s[0] == '-' || s[0] == '+';
        i < n; i++)
        if (!isdigit(s[i]))
            return false;
    return true;
}

void solve() {
    vs mp;

    string s;
    while (readLine(s))
        mp.push_back(s);
    
    vs oldMp = mp;
    set<pair<int, int>> S;
    int m = mp.size(), n = mp[0].size();
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            if (mp[i][j] == '.')
                S.insert({i, j});
    }

    string shapes = "|-F7LJ";
    string const &UP = "F7|.";
    string const &DOWN = "LJ|.";
    string const &LEFT = "FL-.";
    string const &RIGHT = "7J-.";

    string const &_UP = "F7|";
    string const &_DOWN = "LJ|";
    string const &_LEFT = "FL-";
    string const &_RIGHT = "7J-";

    auto isOk = [&](int i, int j, char c) -> bool {
        int ok = true;
        switch (c) {
            case '|':
            {
                ok &= i > 0 && UP.find(mp[i - 1][j]) != string::npos;
                ok &= i + 1 < m && DOWN.find(mp[i + 1][j]) != string::npos;
                ok &= j == 0 || _LEFT.find(mp[i][j - 1]) == string::npos;
                ok &= j + 1 == n || _RIGHT.find(mp[i][j + 1]) == string::npos;
                break ;
            }
            case '-':
            {
                ok &= j > 0 && LEFT.find(mp[i][j - 1]) != string::npos;
                ok &= j + 1 < n && RIGHT.find(mp[i][j + 1]) != string::npos;
                ok &= i == 0 || _UP.find(mp[i - 1][j]) == string::npos;
                ok &= i + 1 == m || _DOWN.find(mp[i + 1][j]) == string::npos;
                break ;
            }
            case 'F':
            {
                ok &= i == 0 || _UP.find(mp[i - 1][j]) == string::npos;
                ok &= j == 0 || _LEFT.find(mp[i][j - 1]) == string::npos;
                ok &= i + 1 < m && DOWN.find(mp[i + 1][j]) != string::npos;
                ok &= j + 1 < n && RIGHT.find(mp[i][j + 1]) != string::npos;
                break ;
            }
            case '7':
            {
                ok &= j + 1 == n || _RIGHT.find(mp[i][j + 1]) == string::npos;
                ok &= i == 0 || _UP.find(mp[i - 1][j]) == string::npos;
                ok &= j > 0 && LEFT.find(mp[i][j - 1]) != string::npos;
                ok &= i + 1 < m && DOWN.find(mp[i + 1][j]) != string::npos;
                break ;
            }
            case 'L':
            {
                ok &= j == 0 || _LEFT.find(mp[i][j - 1]) == string::npos;
                ok &= i + 1 == m || _DOWN.find(mp[i + 1][j]) == string::npos;
                ok &= i > 0 && UP.find(mp[i - 1][j]) != string::npos;
                ok &= j + 1 < n && RIGHT.find(mp[i][j + 1]) != string::npos;
                break ;
            }
            case 'J':
            {
                ok &= j + 1 == n || _RIGHT.find(mp[i][j + 1]) == string::npos;
                ok &= i + 1 == m || _DOWN.find(mp[i + 1][j]) == string::npos;
                ok &= j > 0 && LEFT.find(mp[i][j - 1]) != string::npos;
                ok &= i > 0 && UP.find(mp[i - 1][j]) != string::npos;
            }
        }

        return ok;
    
    };

    bool update = true;
    while (update && !S.empty()) {
        update = false;
        for (auto it = S.begin(); it != S.end();) {
            auto [i, j]  = *it;
            char toPick = '$';

            int cnt = 0;
            for (char c : shapes) {
                if (isOk(i, j, c)) {
                    toPick = c;
                    cnt++;
                }
            }
            if (cnt == 1) {
                update = true;
                mp[i][j] = toPick;
                S.erase(it++);
            }
            else it++;
        }
    }
    printMap(mp);
    ll ans = 0;
    map<char, int> cost = {
        {'.', 0},
        {'#', 0},
        {'|', 2},
        {'-', 3},
        {'F', 5},
        {'7', 7},
        {'L', 11},
        {'J', 13}
    };


    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
                int c = 1 + i + 1000 * j;
                ans += cost[mp[i][j]] * c;
        }
    }

    int cnt = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cnt += mp[i][j] == '.';

    cout << ans << " " << cnt << "\n";
}

map<ll, char> cache;

char dfs(string const &seed, ll pos) {
    int n = seed.size();
    if (pos <= 0)
        return '$';
    if (pos >= 1 && pos <= n)
        return seed[pos - 1];
    if (cache.find(pos) != cache.end())
        return cache[pos];
    ll wanted = -1;
    ll lo = 0, hi = 2 * ceil(sqrtl(pos));
    while (lo <= hi) {
        ll mi = (lo + hi) / 2;
        if (mi * (mi + 1) / 2 >= pos - n) {
            wanted = mi;
            hi = mi - 1;
        }
        else
            lo = mi + 1;
    }
    assert (wanted != -1);
    ll offset = (pos - n) - (wanted * (wanted - 1) / 2);
    assert (offset > 0);
    ll actualPos = 2 * wanted - offset;
    return dfs(seed, actualPos);
}

void solve2() {}