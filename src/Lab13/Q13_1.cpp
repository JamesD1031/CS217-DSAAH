#include<iostream>
using namespace std;

const int INF = 1e9;
int n,m,s,t;
vector<int> adj[10010];
vector<int> radj[10010];
bool reach[10010],valid[10010];
int dist[10010];

void bfs() {
    memset(reach,0,sizeof(reach));
    queue<int> q;

    q.push(t);
    reach[t] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : radj[u]) {
            if (!reach[v]) {
                reach[v] = true;
                q.push(v);
            }
        }
    }
}

int solve() {
    if (!valid[s]) return -1;
    memset(dist, -1, sizeof(dist));
    queue<int> q;
    q.push(s);
    dist[s] = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == t) return dist[t];

        for (int v:adj[u]) {
            if (dist[v] == -1 && valid[v]) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return -1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        radj[v].push_back(u);
    }
    cin >> s >> t;
    bfs();

    for (int i = 1; i <= n; i++) {
        if (!reach[i]) {
            valid[i] = false;
            continue;
        }

        valid[i] = true;
        for (int v : adj[i]) {
            if (!reach[v]) {
                valid[i] = false;
                break;
            }
        }
    }

    cout << solve() << endl;

    return 0;
}