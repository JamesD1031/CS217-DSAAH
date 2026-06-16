#include <bits/stdc++.h>
using namespace std;

const int N = 1000010;

int n, m;
vector<int> g[N];
int distv[N];

pair<int,int> bfs(int s) {
    memset(distv, -1, sizeof distv);
    queue<int> q;
    q.push(s);
    distv[s] = 0;
    int far = s, d = 0, cnt = 0;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        cnt++;
        if (distv[u] > d) {
            d = distv[u];
            far = u;
        }
        for (int v : g[u]) {
            if (distv[v] == -1) {
                distv[v] = distv[u] + 1;
                q.push(v);
            }
        }
    }
    if (s == 1 && cnt != n) return {-1, -1};
    return {far, d};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 0, u, v; i < m; i++) {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    auto p = bfs(1);
    if (p.first == -1) {
        cout << -1 << "\n";
        return 0;
    }

    int cur = p.first, d = p.second;
    for (int i = 0; i < 3; i++) {
        auto t = bfs(cur);
        if (t.second > d) d = t.second;
        cur = t.first;
    }

    int ans = 0;
    long long len = 1;
    while (len < d) {
        len <<= 1;
        ans++;
    }
    cout << ans << "\n";
    return 0;
}
