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
    // if (!line.empty() && line.back() == '\r') line.pop_back();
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


void printMap(vs &m) {
    cout << "---------------- MAP ----------------\n";
    for (string const &s: m)
        cout << s << "\n";
}

ll calc(vs &_map) {
    int m = _map.size(), n = _map[0].size();
    vector<pair<int, int>> shelters, robots;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (_map[i][j] == '@')
                robots.push_back({i, j});
        }
    }

    priority_queue<array<ll, 4>, vector<array<ll, 4>>, greater<array<ll, 4>> > que;
    vector<vector<vector<ll>>> dist(m, vector<vector<ll>>(n, vector<ll>(sz(robots), INT_MAX)));

    for (int k = 0; k < sz(robots); k++) {
        auto [i, j] = robots[k];
        que.push({0, i, j, k});
        dist[i][j][k] = 0;
    }

    map<int, ll> minCost;
    int dirs[] = {-1, 0, 1, 0, -1};
    while (!que.empty()) {
        auto [cost, i, j, k] = que.top();
        que.pop();
        if (_map[i][j] == 'S') {
            if (minCost.find(k) == minCost.end())
                minCost[k] = cost;
            continue ;
        }
        for (int d = 0; d < 4; d++) {
            int ii = i + dirs[d];
            int jj = j + dirs[d + 1];
            if (ii >= 0 && ii < m && jj >= 0 && jj < n && _map[ii][jj] != '#') {
                ll newCost = cost + 1;
                if (find(all(dist[ii][jj]), newCost) != dist[ii][jj].end())
                    continue ;
                if (dist[ii][jj][k] > newCost) {
                    dist[ii][jj][k] = newCost;
                    que.push({newCost, ii, jj, k});
                }
            }
        }
    }

    assert (sz(minCost) == sz(robots));
    ll ans = 0;
    for (auto [_, cost] : minCost)
        ans += cost;
    return ans;
}

void solve() {
    string s;

    vs currMap;
    vector<vector<string>> maps;
    while (readLine(s)) {
        if (s.empty()) {
            maps.push_back(currMap);
            currMap.clear();
        }
        else
            currMap.push_back(s);
    }

    if (!currMap.empty())
        maps.push_back(currMap);
   
    ll ans = 1;
    for (vs &m : maps)
        ans *= calc(m);
    cout << ans << "\n";
}

void pprint(vector<pair<int, int>> const &p) {
    cout << "\n";
    for (pair<int, int> const &x : p) {
        cout << "(" <<  x.first << ", " << x.second << ") ";
    }
}

ll calc2(vs const &_map) {
    int m = _map.size(), n = _map[0].size();
    vector<pair<int, int>> robots, shelters;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (_map[i][j] == '@')
                robots.push_back({i, j});
            else if (_map[i][j] == 'S')
                shelters.push_back({i, j});
        }
    }

    int dirs[] = {-1, 0, 1, 0, -1};
    const int INF = 1e9;

    vector<vector<int>> dist(m, vector<int>(n, INF));
    queue<pair<int, int>> bfs;
    for (auto [i, j] : shelters) {
        dist[i][j] = 0;
        bfs.push({i, j});
    }
    while (!bfs.empty()) {
        auto [i, j] = bfs.front();
        bfs.pop();
        for (int d = 0; d < 4; d++) {
            int ni = i + dirs[d], nj = j + dirs[d + 1];
            if (ni >= 0 && ni < m && nj >= 0 && nj < n
                && _map[ni][nj] != '#' && dist[ni][nj] == INF) {
                dist[ni][nj] = dist[i][j] + 1;
                bfs.push({ni, nj});
            }
        }
    }

    auto h = [&](vector<pair<int, int>> const &r) {
        int mx = 0;
        for (auto [i, j] : r) mx = max(mx, dist[i][j]);
        return mx;
    };

    sort(all(shelters));
    sort(all(robots));

    using State = vector<pair<int, int>>;
    priority_queue<tuple<int, int, State>,
                   vector<tuple<int, int, State>>,
                   greater<>> pq;                    // (f, g, état)
    set<State> seen;

    pq.push({h(robots), 0, robots});
    while (!pq.empty()) {
        auto [f, cost, r] = pq.top();
        pq.pop();

        if (!seen.insert(r).second)
            continue;
        if (r == shelters)
            return cost;

        for (int d = 0; d < 4; d++) {
            int di = dirs[d], dj = dirs[d + 1];
            State nr;
            nr.reserve(r.size());
            bool dead = false;
            for (auto const &p : r) {
                pair<int, int> pp = {p.first + di, p.second + dj};
                if (!(pp.first >= 0 && pp.first < m && pp.second >= 0 && pp.second < n
                      && _map[pp.first][pp.second] != '#'))
                    pp = p;
                if (dist[pp.first][pp.second] == INF)
                    dead = true;
                nr.push_back(pp);
            }
            if (dead) continue;
            sort(all(nr));
            if (adjacent_find(all(nr)) != nr.end())
                continue;
            if (seen.count(nr)) continue;
            pq.push({cost + 1 + h(nr), cost + 1, nr});
        }
    }

    return -1;
}

void solve2() {
    string s;

    vs currMap;
    vector<vector<string>> maps;
    while (readLine(s)) {
        if (s.empty()) {
            maps.push_back(currMap);
            currMap.clear();
        }
        else
            currMap.push_back(s);
    }

    if (!currMap.empty())
        maps.push_back(currMap);

    ll ans = 1;
    for (vs const &m : maps) {
        ll res = calc2(m);
        assert (res != -1);
        ans *= res;
    }
    cout << ans << "\n";
}
