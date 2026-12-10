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

bool isNum(string const &s) {
    int n = s.size();
    for (int i = s[0] == '-' || s[0] == '+';
        i < n; i++)
        if (!isdigit(s[i]))
            return false;
    return true;
}

struct Node {
    string src;
    string dst;
    string type;
    string data;

    Node(string const &src, string const &dst, string const &type,
        string const &data):
            src(src), dst(dst), type(type), data(data) {}
};

unordered_map<string, pair<double, double> > coords;
unordered_map<string, vector<Node> > graph, rgraph;

pair<double, double> dfs(string const &src) {
    if (coords.find(src) != coords.end())
        return coords[src];
    pair<double, double> res;
    for (Node const &node : graph[src]) {
        vs c = split(node.data, ",");
        assert (sz(c) == 2);
        if (node.type == "FROM") {
            assert (isNum(c[0]) && isNum(c[1]));
            double delta_x = stoi(c[0]), delta_y = stoi(c[1]);
            res = dfs(node.dst);
            res.first += delta_x;
            res.second += delta_y;
        }
        else {
            assert (node.type == "BETWEEN");
            string dst1 = c[0], dst2 = c[1];
            pair<double, double> c1 = dfs(dst1);
            pair<double, double> c2 = dfs(dst2);
            res.first = (c1.first + c2.first) / 2;
            res.second = (c1.second + c2.second) / 2;
        }
    }
    return coords[src] = res;
}

void solve() {
    vs mp;
    string s;

    while (readLine(s)) {
        vs text = split(s, " ");
        assert (sz(text) >= 4 && sz(text) <= 6);
        if (sz(text) == 4) {
            vs c = split(text.back(), ",");
            assert (sz(c) == 2);
            assert (isNum(c[0]) && isNum(c[1]));
            int x = stoi(c[0]), y = stoi(c[1]);
            coords[text[0]] = {x, y};
        }
        else if (sz(text) == 5) {
            string src = text[0], dst = text.back();
            graph[src].push_back(Node("", dst, "FROM", text[2]));
        }
        else {
            string src = text[0];
            string data = text[3] + "," + text[5];
            graph[src].push_back(Node("", "", "BETWEEN", data));
        }
    }

    pair<double, double> ans = dfs("SHOVEL");
    cout << ans.first << "," << ans.second << "\n";
}

void solve2() {
    string s;

    vector<Node> nodes;
    while (readLine(s)) {
        vs text = split(s, " ");
        assert (sz(text) >= 4 && sz(text) <= 6);
        if (sz(text) == 4) {
            vs c = split(text.back(), ",");
            assert (sz(c) == 2);
            assert (isNum(c[0]) && isNum(c[1]));
            int x = stoi(c[0]), y = stoi(c[1]);
            string src = text[0];
            coords[src] = {x, y};
        }
        else if (sz(text) == 5) {
            string src = text.back(), dst = text[0], data = text[2];
            nodes.push_back(Node(src, dst, "FROM", data));
        }
        else {
            string src = text[0];
            string d1 = text[3], d2 = text[5];
            nodes.push_back(Node(src, "", "BETWEEN", d1 + "," + d2));
        }
    }

    auto found = [&](string const &src) {
        return coords.find(src) != coords.end();
    };

    bool update = true;
    (void) update;
    while (!found("X")) {
        update = false;
        for (Node const &node : nodes) {
            string const &src = node.src, dst = node.dst, data = node.data;
            vs sp = split(data, ",");
            assert (sz(sp) == 2);
            if (node.type == "FROM") {
                assert (isNum(sp[0]) && isNum(sp[1]));
                int delta_x = stoi(sp[0]), delta_y = stoi(sp[1]);
                if (found(src) && !found(dst)) {
                    auto [x, y] = coords[src];
                    coords[dst] = {x + delta_x, y + delta_y};
                    update = true;
                }
                else if (!found(src) && found(dst)) {
                    auto [x, y] = coords[dst];
                    coords[src] = {x - delta_x, y - delta_y};
                    update = true;
                }
            }
            else {
                string const& d1 = sp[0], d2 = sp[1];
                if (!found(src) && found(d1) && found(d2)) {
                    auto [x1, y1] = coords[d1];
                    auto [x2, y2] = coords[d2];
                    coords[src] = {(x1 + x2) / 2, (y1 + y2) / 2};
                    update = true;
                }
                else if (found(src) && !found(d1) && found(d2)) {
                    auto [x, y] = coords[src];
                    auto [x2, y2] = coords[d2];
                    coords[d1] = {2 * x - x2, 2 * y - y2};
                    update = true;
                }
                else if (found(src) && !found(d2) && found(d1)) {
                    auto [x, y] = coords[src];
                    auto [x1, y1] = coords[d1];
                    coords[d2] = {2 * x - x1, 2 * y - y1};
                    update = true;
                }
            }
        }
    }
    auto [x, y] = coords["X"];
    cout << x << "," << y << "\n";
}