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

    // ios_base::sync_with_stdio(false);
    // cin.tie(nullptr);

#ifndef BONUS
    solve();
#else
    solve2();
#endif
    return 0;
}

/* SOLVE FUNCTIONS */

bool is_num(string const &s) {
    for (char c : s)
        if (!isdigit(c))
            return false;
    return true;
}

void eval(string &res, string const &t) {
    if (res.empty())
        res = "0";
    if (is_num(t))
        res += t;
    else if (t[0] == '*') {
        string curr = t;
        curr.erase(curr.begin());
        ll val = stoll(res);
        ll result = val * stoll(curr);
        res = result != 0 ? to_string(result) : "";
    }
    else if (t[0] == '/') {
        string curr = t;
        curr.erase(curr.begin());
        ll val = stoll(res);
        ll result = val / stoll(curr);
        res = result != 0 ? to_string(result) : "";
    }
    else if (t == "oct") {
        string curr;
        ll val = stoll(res);
        while (val > 0) {
            curr += to_string(val % 8);
            val /= 8;
        }
        if (curr.empty())
            curr = "0";
        reverse(all(curr));
        res = curr;
    }
    else if (t == "bksp")
        res.pop_back();
    else {
        size_t index = t.find("->");
        assert (index != string::npos);
        string first = t.substr(0, index);
        string second = t.substr(index + 2);
        assert (first != second);
        string ans;
        for (int i = 0; i < sz(res); i++) {
            if (res.substr(i, sz(first)) == first)
                ans += second, i += sz(first) - 1;
            else
                ans += res[i];
        }
        res = ans;
    }
    while (!res.empty() && res[0] == '0')
        res.erase(res.begin());
    return ;
}


string evalStr(vs const &commands) {
    string res;

    for (string const &t : commands)
        eval(res, t);
    return res.empty() ? "0" : res;
}

void dfs(set<ll> &seen, vs const &commands, vs &curr) {
    if (curr.size() > 3)
        return ;
    seen.insert( stoll(evalStr(curr)) );
    for (string const &c : commands) {
        curr.push_back(c);
        dfs(seen, commands, curr);
        curr.pop_back();
    }
}

void solve() {
    string s;
    readLine(s);

    vs commands = split(s, " ");
    for (string &s : commands) {
        s.erase(s.begin());
        s.pop_back();
        cout << "command: " << s << "\n";
    }
    vs curr;

    set<ll> seen;
    dfs(seen, commands, curr);
    ll ans = 0;
    for (ll t : seen) {
        ans += t;
    }
    cout << ans << "\n";
}

void solve2() {
    string s;
    readLine(s);

    vs commands = split(s, " ");
    for (string &s : commands) {
        s.erase(s.begin());
        s.pop_back();
        cout << "command: " << s << "\n";
    }

    set<ll> seen;
    queue<string> que;

    que.push("");
    seen.insert(0);
    while (!que.empty()) {
        string curr = que.front();
        que.pop();
        
        for (string const &s : commands) {
            string res = curr;
            eval(res, s);
            if (!res.empty() && sz(res) <= 4 && seen.find(stoll(res)) == seen.end()) {
                seen.insert(stoll(res));
                que.push(res);
            }
        }
    }

    ll ans = 0;
    for (ll x : seen) {
        ans += x;
    }
    cout << ans << "\n";
}