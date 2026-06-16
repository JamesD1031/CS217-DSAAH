#include <limits.h>
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long value;
    int index;
    Node *prev;
    Node *next;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<pair<long long, int> > vp;
    for (int i = 1; i <= n; i++) vp.push_back(make_pair(a[i], i));
    sort(vp.begin(), vp.end());

    vector<Node *> byIndex(n + 1, nullptr);
    Node *head = nullptr;
    Node *cur = nullptr;
    for (int i = 0; i < n; i++) {
        Node *nd = new Node;
        nd->value = vp[i].first;
        nd->index = vp[i].second;
        nd->prev = cur;
        nd->next = nullptr;
        if (cur) cur->next = nd;
        else head = nd;
        cur = nd;
        byIndex[nd->index] = nd;
    }

    vector<pair<long long, int> > ans;
    if (n >= 2) ans.reserve(n - 1);
    for (int i = n; i >= 2; i--) {
        Node *x = byIndex[i];

        long long bestD = LLONG_MAX;
        long long bestVal = LLONG_MAX;
        int bestJ = -1;

        if (x->prev) {
            long long d = llabs(x->value - x->prev->value);
            long long v = x->prev->value;
            int j = x->prev->index;
            if (d < bestD || (d == bestD && (bestJ == -1 || v < bestVal || (v == bestVal && j < bestJ)))) {
                bestD = d;
                bestVal = v;
                bestJ = j;
            }
        }
        if (x->next) {
            long long d = llabs(x->value - x->next->value);
            long long v = x->next->value;
            int j = x->next->index;
            if (d < bestD || (d == bestD && (bestJ == -1 || v < bestVal || (v == bestVal && j < bestJ)))) {
                bestD = d;
                bestVal = v;
                bestJ = j;
            }
        }

        ans.push_back({bestD, bestJ});

        if (x->prev) x->prev->next = x->next;
        if (x->next) x->next->prev = x->prev;
    }


    for (int k = (int) ans.size() - 1; k >= 0; k--) {
        cout << ans[k].first << " " << ans[k].second << "\n";
    }
    return 0;
}
