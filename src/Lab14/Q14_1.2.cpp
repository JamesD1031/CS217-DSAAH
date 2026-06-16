#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;

ll gcd(ll a, ll b) {
  while (b != 0) {
    ll t = a % b;
    a = b;
    b = t;
  }
  return a;
}

using i128 = __int128_t;

i128 gcd(i128 a, i128 b) {
  while (b) {
    i128 t = a % b;
    a = b;
    b = t;
  }
  return a;
}

struct Fraction {
  i128 p = 0, q = 1;

  void simplify() {
    if (p == 0) {
      q = 1;
      return;
    }
    i128 g = gcd(p, q);
    p /= g;
    q /= g;
  }

  void add(const Fraction &f) {
    i128 g = gcd(q, f.q);
    i128 np = p * (f.q / g) + f.p * (q / g);
    i128 nq = (q / g) * f.q;
    i128 g2 = gcd(np, nq);
    p = np / g2;
    q = nq / g2;
  }

  void div(int k) {
    i128 kk = k;
    i128 g = gcd(p, kk);
    p /= g;
    kk /= g;
    q *= kk;
    simplify();
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int out[100009];
  int in[100009];
  vector<int> adj[100009];
  Fraction water[100009];

  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    out[i] = 0;
    in[i] = 0;
    water[i] = {0, 1};
  }

  for (int i = 1; i <= n; i++) {
    int d;
    cin >> d;
    out[i] = d;
    for (int j = 0; j < d; j++) {
      int a;
      cin >> a;
      adj[i].push_back(a);
      in[a]++;
    }
  }

  for (int i = 1; i <= m; i++) {
    water[i] = {1, 1};
  }

  int q[100009];
  int h = 0, t = 0;

  for (int i = 1; i <= n; i++) {
    if (in[i] == 0)
      q[t++] = i;
  }

  while (h < t) {
    int cur = q[h++];
    if (out[cur] > 0) {
      Fraction share = water[cur];
      share.div(out[cur]);

      for (int i = 0; i < adj[cur].size(); i++) {
        int next = adj[cur][i];
        water[next].add(share);
        in[next]--;
        if (in[next] == 0) {
          q[t++] = next;
        }
      }
    }
  }

  for (int i = 1; i <= n; i++) {
    if (out[i] == 0) {
      water[i].simplify();
      cout << (ll)water[i].p << " " << (ll)water[i].q << "\n";
    }
  }

  return 0;
}