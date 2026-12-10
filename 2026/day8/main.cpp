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
    string s, p, l;
    readLine(s);
    readLine(p);
    readLine(l);

    vs sp0 = split(s, ":");
    vs sp = split(p, ":");
    vs sp2 = split(l, ":");

    assert (sz(sp0) == 2);
    assert (sz(sp) == 2);
    assert (sz(sp2) == 2);

    string pStr = trim(sp[1]);
    string seed = trim(sp0[1]);
    string lStr = trim(sp2[1]);

    assert (isNum(pStr) && isNum(lStr));
    int passwordStart = stoi(pStr) - 1;
    int passwordLength = stoi(lStr);

    int len = 1, pos = 0;
    while (passwordStart >= sz(seed) || passwordStart + passwordLength > sz(seed)) {
        string curr = seed.substr(pos, len);
        reverse(all(curr));
        seed += curr;
        pos++;
        len++;
    }

    cout << seed.substr(passwordStart, passwordLength) << "\n";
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

void solve2() {
    string s, p, l;
    readLine(s);
    readLine(p);
    readLine(l);

    vs sp0 = split(s, ":");
    vs sp = split(p, ":");
    vs sp2 = split(l, ":");

    assert (sz(sp0) == 2);
    assert (sz(sp) == 2);
    assert (sz(sp2) == 2);

    string pStr = trim(sp[1]);
    string seed = trim(sp0[1]);
    string lStr = trim(sp2[1]);

    assert (isNum(pStr) && isNum(lStr));
    long long passwordStart = stoi(pStr);
    long long passwordLength = stoi(lStr);

    passwordStart += 100000000000000LL;

    string ans;
    for (int i = 0; i < passwordLength; i++)
        ans.push_back(dfs(seed, passwordStart + i));

    cout << ans << "\n";
}