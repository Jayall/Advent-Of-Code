#include <bits/stdc++.h>

using namespace std;

void solve() {
  string s;

  map<int, int> cnt;
  while (getline(cin, s)) {
    if (s.empty())
      break ;
    int x = stoi(s);
    cnt[x]++;
  }

  vector<pair<int, int>> pairs;
  for (auto [k, v] : cnt)
    pairs.push_back({v, k});

  sort(pairs.begin(), pairs.end());

  long long ans = 1;
  for (int i = 0; i < 3; i++)
    ans *= pairs[i].second;
  cout << ans << "\n";
}

int main() {
  freopen("input.txt", "r", stdin);
  // cin.tie(nullptr)->sync_with_stdio(false);
  solve();
  return 0;
}
