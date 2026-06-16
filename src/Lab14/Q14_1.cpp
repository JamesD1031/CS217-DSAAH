#include <iostream>
#include <numeric>
using namespace std;
typedef long long ll;

struct Fraction {
    ll p, q;
    void simplify() {
        if (q == 0) return;
        ll g = gcd(p, q);
        p /= g; q /= g;
    }

    void add(Fraction f) {
        f.simplify();
        simplify();
        p = p * f.q + q * f.p;
        q = q * f.q;
        simplify();
    }

    void div(int k) {
        q *= k;
        simplify();
    }
};

int main() {
    int out[100009];
    int in[100009];
    vector<Fraction> adj[100009];
    Fraction water[100009];

    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int d,a;
        cin >> d;
        out[i] = d;
        while (cin >> a) {
            adj[a].push_back({1,d});
        }
    }
    return 0;
}
