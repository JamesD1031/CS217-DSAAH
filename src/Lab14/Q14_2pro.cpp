#include <iostream>
using namespace std;
typedef long long ll;
static const int N = 256;

static ll count(const vector<bitset<N>> &bg, const vector<bitset<N>> &rg,
                int n) {

  vector<int> vis(n, 0), order;
  order.reserve(n);

  bitset<N> unvis;
  for (int i = 0; i < n; i++)
    unvis.set(i);

  auto dfs1 = [&](auto &&self, int u) -> void {
    vis[u] = 1;
    unvis.reset(u);

    while (true) {
      bitset<N> tmp = bg[u] & unvis;
      int v = (int)tmp._Find_first();
      if (v >= n)
        break;
      self(self, v);
    }
    order.push_back(u);
  };

  for (int i = 0; i < n; i++) {
    if (!vis[i])
      dfs1(dfs1, i);
  }

  vector<int> comp(n, -1);
  vector<int> comps;
  comps.reserve(n);

  bitset<N> uncolored;
  for (int i = 0; i < n; i++)
    uncolored.set(i);

  auto dfs2 = [&](auto &&self, int u, int cid) -> void {
    comp[u] = cid;
    comps[cid]++;
    uncolored.reset(u);

    while (true) {
      bitset<N> tmp = rg[u] & uncolored;
      int v = (int)tmp._Find_first();
      if (v >= n)
        break;
      self(self, v, cid);
    }
  };

  for (int i = n - 1; i >= 0; i--) {
    int u = order[i];
    if (comp[u] != -1)
      continue;
    comps.push_back(0);
    dfs2(dfs2, u, (int)comps.size() - 1);
  }

  ll ans = 0;
  for (int s : comps)
    ans += 1LL * s * (s - 1) / 2;
  return ans;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;

  vector<vector<unsigned char>> g(n, vector<unsigned char>(n, 0));
  vector<bitset<N>> bg(n), rg(n);

  for (int i = 0; i < n; i++) {
    string s;
    cin >> s;
    for (int j = 0; j < n; j++) {
      g[i][j] = (s[j] == '1');
      if (g[i][j]) {
        bg[i].set(j);
        rg[j].set(i);
      }
    }
  }

  for (int day = 0; day < m; day++) {
    int k;
    cin >> k;
    for (int i = 0; i < k; i++) {
      int u, v;
      cin >> u >> v;
      u--;
      v--;
      g[u][v] ^= 1;
      if (g[u][v]) {
        bg[u].set(v);
        rg[v].set(u);
      } else {
        bg[u].reset(v);
        rg[v].reset(u);
      }
    }
    cout << count(bg, rg, n) << "\n";
  }
  return 0;
}
