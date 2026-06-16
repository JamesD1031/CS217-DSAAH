#include <algorithm>
#include <cstring>
#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;

struct Edge {
  int u, v;
  ll w;
  bool operator<(const Edge &o) const { return w < o.w; }
};

Edge edge[2000005];
ll cost[15];
bool h[15];
int f[10020];
int n, m, k;

int find(int x) { return f[x] == x ? x : f[x] = find(f[x]); }

ll kruskal(int exn, int E) {
  for (int i = 1; i <= n + k; i++)
    f[i] = i;
  ll total = 0;
  int cnt = 0;
  for (int i = 1; i <= E; i++) {
    if (edge[i].u > n && !h[edge[i].u - n])
      continue;
    if (edge[i].v > n && !h[edge[i].v - n])
      continue;
    int fu = find(edge[i].u), fv = find(edge[i].v);
    if (fu != fv) {
      f[fu] = fv;
      total += edge[i].w;
      cnt++;
      if (cnt == n + exn - 1)
        break;
    }
  }
  return total;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n >> m >> k;

  for (int i = 1; i <= m; i++) {
    cin >> edge[i].u >> edge[i].v >> edge[i].w;
  }

  sort(edge + 1, edge + 1 + m);
  for (int i = 1; i <= n; i++)
    f[i] = i;

  int E = 0;
  for (int i = 1; i <= m; i++) {
    if (find(edge[i].u) != find(edge[i].v)) {
      f[find(edge[i].u)] = find(edge[i].v);
      edge[++E] = edge[i];
      if (E == n - 1)
        break;
    }
  }

  for (int i = 1; i <= k; i++) {
    cin >> cost[i];
    for (int j = 1; j <= n; j++) {
      ll p;
      cin >> p;
      edge[++E] = {n + i, j, p};
    }
  }

  sort(edge + 1, edge + 1 + E);

  ll ans = 1e18;
  for (int mask = 0; mask < (1 << k); mask++) {
    memset(h, false, sizeof h);
    ll l = 0;
    int cnt = 0;
    for (int j = 1; j <= k; j++) {
      if (mask & (1 << (j - 1))) {
        cnt++;
        h[j] = true;
        l += cost[j];
      }
    }
    ll res = l + kruskal(cnt, E);
    if (res < ans)
      ans = res;
  }

  cout << ans << '\n';
  return 0;
}