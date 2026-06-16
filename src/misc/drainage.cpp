#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;
using i128 = __int128_t;

i128 gcd(i128 a, i128 b) {
    while (b) {
        i128 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

void update(i128 &x1, i128 &y1, i128 x2, i128 y2) {
    i128 lcm = y1 / gcd(y1, y2) * y2;
    x1 = x1 * (lcm / y1) + x2 * (lcm / y2);
    y1 = lcm;
}

void output(i128 x) {
    if (x > 9)
        output(x / 10);
    putchar(x % 10 + '0');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int out[100009];
    int in[100009];
    vector<int> adj[100009];
    i128 wx[100009], wy[100009];

    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        out[i] = 0;
        in[i] = 0;
        wx[i] = 0;
        wy[i] = 1;
    }

    for (int i = 1; i <= m; i++) wx[i] = 1;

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

    int q[100009];
    int h = 0, t = 0;

    for (int i = 1; i <= m; i++) {
        q[t++] = i;
    }

    while (h < t) {
        int cur = q[h++];
        if (out[cur] > 0) {
            for (size_t i = 0; i < adj[cur].size(); i++) {
                int next = adj[cur][i];
                update(wx[next], wy[next], wx[cur], (i128) out[cur] * wy[cur]);
                in[next]--;
                if (in[next] == 0) {
                    q[t++] = next;
                }
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (out[i] == 0) {
            i128 g = gcd(wx[i], wy[i]);
            output(wx[i] / g);
            putchar(' ');
            output(wy[i] / g);
            putchar('\n');
        }
    }

    return 0;
}
