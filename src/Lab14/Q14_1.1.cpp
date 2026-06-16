#include <iostream>// gpt
#include <vector>
#include <queue>
using namespace std;

typedef long long ll;

ll my_gcd(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

struct Fraction {
    ll p, q; // p/q

    Fraction(ll _p = 0, ll _q = 1) {
        p = _p; q = _q;
        simplify();
    }

    void simplify() {
        if (p == 0) { q = 1; return; }
        if (q < 0) { q = -q; p = -p; }
        ll g = my_gcd(p, q);
        p /= g; q /= g;
    }

    void add(Fraction f) {
        f.simplify();
        simplify();
        if (f.p == 0) return;
        if (p == 0) { p = f.p; q = f.q; return; }

        ll g = my_gcd(q, f.q);
        ll lcm = (q / g) * f.q;

        ll left_mul = f.q / g;
        ll right_mul = q / g;

        p = p * left_mul + f.p * right_mul;
        q = lcm;
        simplify();
    }

    void div(ll k) {
        if (p == 0) return;
        ll g = my_gcd(p, k);
        p /= g;
        k /= g;
        q *= k;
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
        in[i] = 0;
        out[i] = 0;
        water[i] = Fraction(0, 1);
    }

    for (int i = 1; i <= n; i++) {
        int d, a;
        cin >> d;
        out[i] = d;
        for (int j = 0; j < d; j++) {
            cin >> a;
            adj[i].push_back(a);
            in[a]++; // 入度
        }
    }

    // 入口点 1..m 每个 1 吨
    for (int i = 1; i <= m; i++) {
        water[i] = Fraction(1, 1);
    }

    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (in[i] == 0) q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (out[u] > 0) {
            Fraction send = water[u];
            send.div(out[u]);

            for (int i = 0; i < (int)adj[u].size(); i++) {
                int v = adj[u][i];
                water[v].add(send);
                in[v]--;
                if (in[v] == 0) q.push(v);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (out[i] == 0) {
            water[i].simplify();
            cout << water[i].p << " " << water[i].q << "\n";
        }
    }

    return 0;
}
