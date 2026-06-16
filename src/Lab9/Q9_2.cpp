#include<iostream>
#include<vector>
#include<sstream>
#include<cstdint>
#include<string>
using namespace std;

struct Node {
    uint8_t op = 0;
    uint8_t val = 0;
    uint8_t eff = 0;
    int l = -1, r = -1;
    int var = -1;
};

vector<Node> G;
vector<int> st;
vector<int> leaf;

int main() {
    string s;
    while (s.empty()) getline(cin, s);

    vector<string> units;
    {
        stringstream ss(s);
        string token;
        while (ss >> token) units.push_back(token);
    }

    int n;
    cin >> n;
    vector<uint8_t> x(n + 1);
    for (int i = 1; i <= n; i++) {
        int v;
        cin >> v;
        x[i] = (int) (v & 1);
    }

    int q;
    cin >> q;
    vector<int> queries(q);
    for (int i = 0; i < q; i++) cin >> queries[i];

    G.clear();
    G.reserve(units.size());
    st.clear();
    st.reserve(units.size());
    leaf.assign(n + 1, -1);

    auto new_node = [&](uint8_t op, int l = -1, int r = -1, int var = -1, uint8_t val = 0) {
        G.push_back(Node{op, val, 0, l, r, var,});
        return (int) G.size() - 1;
    };

    for (const string &tok: units) {
        if (!tok.empty() && tok[0] == 'x') {
            int id = stoi(tok.substr(1));
            int node_id = new_node(0, -1, -1, id, x[id]);
            leaf[id] = node_id;
            st.push_back(node_id);
        } else if (tok == "!") {
            int a = st.back();
            st.pop_back();
            int node_id = new_node(1, a, -1, -1, (uint8_t)!G[a].val);
            st.push_back(node_id);
        } else if (tok == "&" || tok == "|") {
            int b = st.back();
            st.pop_back();
            int a = st.back();
            st.pop_back();
            uint8_t v;
            uint8_t op = (tok == "&") ? 2 : 3;
            if (op == 2) v = (uint8_t) (G[a].val & G[b].val);
            else v = (uint8_t) (G[a].val | G[b].val);
            int node_id = new_node(op, a, b, -1, v);
            st.push_back(node_id);
        }
    }

    int index = st.back();
    uint8_t root = G[index].val;
    {
        vector<int> stk;
        stk.reserve(G.size());
        stk.push_back(index);
        G[index].eff = 1;
        while (!stk.empty()) {
            int node = stk.back();
            stk.pop_back();
            uint8_t e = G[node].eff;

            if (G[node].op == 1) {
                int a = G[node].l;
                if (a!= -1) {
                    if (!G[a].eff && e) G[a].eff = e;
                    if (e) stk.push_back(a);
                }

            } else if (G[node].op == 2) {
                int L = G[node].l;
                int R = G[node].r;
                if (L != -1) {
                    auto ne = (uint8_t) (e & G[R].val);
                    if (ne && !G[L].eff) G[L].eff = ne;
                    if (ne) stk.push_back(L);
                }
                if (R != -1) {
                    auto ne = (uint8_t) (e & G[L].val);
                    if (ne && !G[R].eff) G[R].eff = ne;
                    if (ne) stk.push_back(R);
                }
            } else if (G[node].op == 3) {
                int L = G[node].l;
                int R = G[node].r;
                if (L != -1) {
                    auto ne = (uint8_t) (e & (1 - G[R].val));
                    if (ne && !G[L].eff) G[L].eff = ne;
                    if (ne) stk.push_back(L);
                }
                if (R != -1) {
                    auto ne = (uint8_t) (e & (1 - G[L].val));
                    if (ne && !G[R].eff) G[R].eff = ne;
                    if (ne) stk.push_back(R);
                }
            }
        }
    }

    for (int id: queries) {
        int u = leaf[id];
        auto ans = (uint8_t) (root ^ (G[u].eff));
        cout << (int) ans << endl;
    }

    return 0;
}
