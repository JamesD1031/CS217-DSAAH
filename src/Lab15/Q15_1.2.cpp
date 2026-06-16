#include <bits/stdc++.h>
using namespace std;

static const long long INF = (1LL << 62);

struct MinHeap {
    vector<int> heap;
    vector<int> pos;
    vector<long long> &dist;

    MinHeap(int n, vector<long long> &dist) : dist(dist) {
        heap.resize(n);
        pos.resize(n);
        for (int i = 0; i < n; i++) {
            heap[i] = i;
            pos[i] = i;
        }
    }

    bool empty() const {
        return heap.empty();
    }

    bool contains(int v) const {
        return pos[v] != -1;
    }

    void build() {
        for (int i = (int)heap.size() / 2; i-- > 0; ) {
            siftDown(i);
        }
    }

    int extractMin() {
        int ret = heap[0];
        swapNode(0, (int)heap.size() - 1);
        heap.pop_back();
        pos[ret] = -1;
        if (!heap.empty()) siftDown(0);
        return ret;
    }

    void decreaseKey(int v) {
        int i = pos[v];
        if (i == -1) return;
        siftUp(i);
    }

private:
    void swapNode(int i, int j) {
        int a = heap[i], b = heap[j];
        heap[i] = b;
        heap[j] = a;
        pos[a] = j;
        pos[b] = i;
    }

    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (dist[heap[p]] <= dist[heap[i]]) break;
            swapNode(p, i);
            i = p;
        }
    }

    void siftDown(int i) {
        int n = (int)heap.size();
        while (true) {
            int l = i * 2 + 1;
            int r = i * 2 + 2;
            int best = i;

            if (l < n && dist[heap[l]] < dist[heap[best]]) best = l;
            if (r < n && dist[heap[r]] < dist[heap[best]]) best = r;

            if (best == i) break;
            swapNode(i, best);
            i = best;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    vector<int> head(n, -1);
    vector<int> to(m), nxt(m);
    vector<int> w(m);
    int ecnt = 0;

    auto addEdge = [&](int a, int b, int c) {
        to[ecnt] = b;
        w[ecnt] = c;
        nxt[ecnt] = head[a];
        head[a] = ecnt;
        ecnt++;
    };

    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        addEdge(a, b, c);
    }

    vector<long long> dist(n, INF);
    vector<int> pre(n, -1);

    dist[s] = 0;

    MinHeap pq(n, dist);
    pq.build();

    while (!pq.empty()) {
        int u = pq.extractMin();
        if (dist[u] == INF) break;     // 剩下的都不可达了
        if (u == t) break;             // single-pair：找到 t 可以提前停

        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!pq.contains(v)) continue;

            long long nd = dist[u] + (long long)w[e];
            if (nd < dist[v]) {
                dist[v] = nd;
                pre[v] = u;
                pq.decreaseKey(v);
            }
        }
    }

    if (dist[t] == INF) {
        cout << -1 << "\n";
        return 0;
    }

    vector<int> verts;
    for (int v = t; v != -1; v = pre[v]) {
        verts.push_back(v);
        if (v == s) break;
    }

    if (verts.back() != s) {
        cout << -1 << "\n";
        return 0;
    }

    reverse(verts.begin(), verts.end());

    cout << dist[t] << " " << (int)verts.size() - 1 << "\n";
    for (int i = 0; i + 1 < (int)verts.size(); i++) {
        cout << verts[i] << " " << verts[i + 1] << "\n";
    }

    return 0;
}
