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

void solve() {
    string s;
    map<int, vector<int>> graph;
    map<int, int> degree;

    while (readLine(s)) {
        vs parts = split(s, "-");
        assert (sz(parts) == 2);
        int u = stoi(parts[0]);
        vs neis = split(parts[1], ",");
        for (string const &nei : neis) {
            int v = stoi(nei);
            graph[u].push_back(v);
            graph[v].push_back(u);
            degree[u]++;
            degree[v]++;
        }
    }

    vector<int> corners;
    for (const auto &p : degree) {
        if (p.second == 2) {
            corners.push_back(p.first);
        }
    }

    assert (sz(corners) == 4);
    vector<map<int, int>> dist(4);
    for (int i = 0; i < 4; i++) {
        int u = corners[i];
        queue<int> que;
        que.push(u);
        dist[i][u] = 0;
        while (!que.empty()) {
            int node = que.front();
            que.pop();

            for (int v : graph[node]) {
                if (dist[i].find(v) == dist[i].end()) {
                    que.push(v);
                    dist[i][v] = dist[i][node] + 1;
                }
            }
        }
    }

    int ans = -1;
    for (auto &[node, _] : graph) {
        int ref = -1;
        bool ok = true;
        for (int j = 0; j < 4; j++) {
            int curr_dist = dist[j][node];
            if (ref == -1) ref = curr_dist;
            else if (ref != curr_dist) {
                ok = false;
                break;
            }
        }
        if (ok) {
            ans = node;
            break;
        }
    }

    assert (ans != -1);
    cout << ans << "\n";
}

void solve2() {}