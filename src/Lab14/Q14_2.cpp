// #include <bits/stdc++.h>
#include <iostream>
using namespace std;
typedef long long ll;

static const int N = 260;
static const int B = 8;

struct Bitset {
  unsigned dat[B];

  void reset() { memset(dat, 0, sizeof(dat)); }
  void setAll() { memset(dat, 0xff, sizeof(dat)); }

  void set(int x) { dat[x >> 5] |= 1u << (x & 31); }
  void resetBit(int x) { dat[x >> 5] &= ~(1u << (x & 31)); }
  void flip(int x) { dat[x >> 5] ^= 1u << (x & 31); }
  bool test(int x) const { return (dat[x >> 5] >> (x & 31)) & 1u; }
};

static int n, m;
static int bcnt;
static unsigned mask;

static Bitset G[N], rG[N], vis;
static int order[N], ordsz;
static int comps[N];

static void setvis() {
  for (int i = 0; i < bcnt; i++)
    vis.dat[i] = 0xffffffffu;
  if (bcnt)
    vis.dat[bcnt - 1] &= mask;
  for (int i = bcnt; i < B; i++)
    vis.dat[i] = 0;
}

static void dfs(int u) {
  vis.flip(u);
  while (true) {
    int v = -1;
    for (int i = 0; i < bcnt; i++) {
      unsigned tmp = vis.dat[i] & G[u].dat[i];
      if (tmp) {
        v = (i << 5) | __builtin_ctz(tmp);
        break;
      }
    }
    if (v == -1)
      break;
    dfs(v);
  }
  order[ordsz++] = u;
}

static int size(int start_node) {
  static int st[N];
  int top = 0;

  st[top++] = start_node;
  vis.flip(start_node);
  int size = 1;

  while (top) {
    int u = st[--top];
    for (int i = 0; i < bcnt; i++) {
      unsigned mask = vis.dat[i] & rG[u].dat[i];
      if (!mask)
        continue;

      vis.dat[i] &= ~mask;

      while (mask) {
        int v = (i << 5) | __builtin_ctz(mask);
        mask &= mask - 1;
        st[top++] = v;
        size++;
      }
    }
  }
  return size;
}

static ll count() {
  ordsz = 0;

  setvis();
  for (int i = 0; i < n; i++) {
    if (vis.test(i))
      dfs(i);
  }

  setvis();
  ll ans = 0;

  int ccnt = 0;
  for (int i = ordsz - 1; i >= 0; i--) {
    int u = order[i];
    if (!vis.test(u))
      continue;
    int s = size(u);
    comps[ccnt++] = s;
    ans += 1LL * s * (s - 1) / 2;
  }
  return ans;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n >> m;

  bcnt = (n + 31) >> 5;
  int r = n & 31;
  mask = r ? ((1u << r) - 1u) : 0xffffffffu;

  vector<vector<unsigned char>> g(n, vector<unsigned char>(n, 0));
  for (int i = 0; i < n; i++) {
    string s;
    cin >> s;
    G[i].reset();
    rG[i].reset();
    for (int j = 0; j < n; j++) {
      g[i][j] = (s[j] == '1');
      if (g[i][j]) {
        G[i].set(j);
        rG[j].set(i);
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
        G[u].set(v);
        rG[v].set(u);
      } else {
        G[u].resetBit(v);
        rG[v].resetBit(u);
      }
    }
    cout << count() << "\n";
  }
  return 0;
}
