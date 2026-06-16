#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;

const ll INF = 1e18;
const int N = 500005;

int n, m, src, dst;
vector<pair<int, ll>> adj[N];

ll dist[N];
int pre[N];

int heap[N], sz;
int pos[N];

void hswap(int i, int j) {
  pos[heap[i]] = j;
  pos[heap[j]] = i;
  int tmp = heap[i];
  heap[i] = heap[j];
  heap[j] = tmp;
}

void up(int i) {
  while (i > 0) {
    int fa = (i - 1) / 2;
    if (dist[heap[fa]] <= dist[heap[i]])
      break;
    hswap(i, fa);
    i = fa;
  }
}

void down(int i) {
  while (true) {
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    int mi = i;
    if (l < sz && dist[heap[l]] < dist[heap[mi]])
      mi = l;
    if (r < sz && dist[heap[r]] < dist[heap[mi]])
      mi = r;
    if (mi == i)
      break;
    hswap(i, mi);
    i = mi;
  }
}

void push(int v) {
  heap[sz] = v;
  pos[v] = sz;
  sz++;
  up(sz - 1);
}

int pop() {
  int ret = heap[0];
  pos[ret] = -1;
  sz--;
  if (sz > 0) {
    heap[0] = heap[sz];
    pos[heap[0]] = 0;
    down(0);
  }
  return ret;
}

void decreaseKey(int v) {
  if (pos[v] == -1)
    push(v);
  else
    up(pos[v]);
}

void dijkstra() {
  for (int i = 0; i < n; i++) {
    dist[i] = INF;
    pre[i] = -1;
    pos[i] = -1;
  }
  dist[src] = 0;
  sz = 0;
  push(src);

  while (sz > 0) {
    int u = pop();
    for (auto &e : adj[u]) {
      int v = e.first;
      ll w = e.second;
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        pre[v] = u;
        decreaseKey(v);
      }
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n >> m >> src >> dst;
  for (int i = 0; i < m; i++) {
    int a, b;
    ll c;
    cin >> a >> b >> c;
    adj[a].push_back({b, c});
  }

  dijkstra();

  if (dist[dst] == INF) {
    cout << -1 << "\n";
    return 0;
  }

  vector<pair<int, int>> path;
  int cur = dst;
  while (pre[cur] != -1) {
    path.push_back({pre[cur], cur});
    cur = pre[cur];
  }

  cout << dist[dst] << " " << path.size() << "\n";
  for (int i = (int)path.size() - 1; i >= 0; i--) {
    cout << path[i].first << " " << path[i].second << "\n";
  }
  return 0;
}