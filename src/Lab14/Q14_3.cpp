#include <iostream>
#include <string>
#include <vector>
using namespace std;

static inline int Node(int lit, int n) {
    if (lit > 0) return lit;
    return n + (-lit);
}

static inline int Neg(int u, int n) {
    if (u <= n) return u + n;
    return u - n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0, m = 0;
    string tok;

    while (cin >> tok) {
        if (tok == "c") {
            string line;
            getline(cin, line);
            continue;
        }
        if (tok == "p") {
            cin >> tok >> n >> m;
            break;
        }
    }

    int V = 2 * n;
    int E = 2 * m;
    vector<int> head(V + 1, -1), rhead(V + 1, -1);
    vector<int> to(E), nxt(E), rto(E), rnxt(E);
    int ec = 0, rec = 0;

    auto addEdge = [&](int u, int v) {
        to[ec] = v;
        nxt[ec] = head[u];
        head[u] = ec;
        ec++;
        rto[rec] = u;
        rnxt[rec] = rhead[v];
        rhead[v] = rec;
        rec++;
    };

    for (int i = 0; i < m; i++) {
        int a, b, z;
        cin >> a >> b >> z;
        int u = Node(a, n);
        int v = Node(b, n);
        addEdge(Neg(u, n), v);
        addEdge(Neg(v, n), u);
    }

    vector<char> vis(V + 1, 0);
    vector<int> it(V + 1, -1);
    vector<int> st;
    vector<int> order;
    st.reserve(64);
    order.reserve(V);

    for (int s = 1; s <= V; s++) {
        if (vis[s]) continue;
        vis[s] = 1;
        it[s] = head[s];
        st.push_back(s);
        while (!st.empty()) {
            int u = st.back();
            int &e = it[u];
            if (e == -1) {
                order.push_back(u);
                st.pop_back();
                continue;
            }
            int v = to[e];
            e = nxt[e];
            if (!vis[v]) {
                vis[v] = 1;
                it[v] = head[v];
                st.push_back(v);
            }
        }
    }

    vector<int> comp(V + 1, 0);
    int cid = 0;
    st.clear();
    st.reserve(64);

    for (int i = V - 1; i >= 0; i--) {
        int s = order[i];
        if (comp[s]) continue;
        cid++;
        comp[s] = cid;
        st.push_back(s);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int e = rhead[u]; e != -1; e = rnxt[e]) {
                int v = rto[e];
                if (!comp[v]) {
                    comp[v] = cid;
                    st.push_back(v);
                }
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (comp[i] == comp[i + n]) {
            cout << "s UNSATISFIABLE\n";
            return 0;
        }
    }

    cout << "s SATISFIABLE\n";
    cout << "v";
    for (int i = 1; i <= n; i++) {
        bool val = comp[i] > comp[i + n];
        cout << ' ' << (val ? i : -i);
    }
    cout << " 0\n";
    return 0;
}

