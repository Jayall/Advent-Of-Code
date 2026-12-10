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

void solve() {
  string s = "roygbv";
  string t;
  readLine(t);

  vector<int> cnt(26);
  for (char c : t)
    cnt[c - 'a']++;

  int ans = 0;
  int index = 0;
  while (accumulate(all(cnt), 0) > 0) {
    int dist = sz(s);
    for (int j = 0; j < sz(s); j++) {
      int c = s[(index - j + sz(s)) % sz(s)] - 'a';
      if (cnt[c] > 0) {
        index = (index - j + sz(s)) % sz(s);
        ans += dist - j;
        cnt[c]--;
        break ;
      }
    }
  }

  cout << ans << "\n";
}

int main() {
#ifndef ONLINE_JUDGE
    if (!freopen("input.txt", "r", stdin)) {
        cerr << "Could not open input.txt\n";
        return 1;
    }
#endif

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
