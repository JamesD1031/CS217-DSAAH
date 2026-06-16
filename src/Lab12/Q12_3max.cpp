//#include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>
using namespace std;

struct Person {
    int l, r, id;
};

void solve() {
    int n;
    long long k;
    cin >> n >> k;

    vector<Person> g;
    g.reserve(n + 5);

    for (int i = 0; i < n; i++) {
        int L, R;
        cin >> L >> R;
        g.push_back({L, R, i + 1});
    }

    vector<int> used(n + 1, 0);
    vector<int> ans;
    ans.reserve(n);

    long long sum = 0;
    long long cur = k;

    sort(g.begin(), g.end(),
         [](const Person &a, const Person &b) {
             if (a.l != b.l) return a.l < b.l;
             return a.r > b.r;
         });

    for (int i = 0; i < n; ++i) {
        int L = g[i].l, R = g[i].r, id = g[i].id;

        if (L <= cur && R <= cur) continue;

        if (L > cur) {
            sum += (long long)L - cur;
            cur = L;
        }

        sum += (long long)R - L;
        cur = R;

        ans.push_back(id);
        used[id] = 1;
    }

    sort(g.begin(), g.end(),
         [](const Person &a, const Person &b) {
             if (a.r != b.r) return a.r > b.r;
             return a.l < b.l;
         });

    for (int i = 0; i < n; ++i) {
        int id = g[i].id;
        if (used[id]) continue;
        sum += (long long)g[i].r - g[i].l;
        ans.push_back(id);
        used[id] = 1;
    }

    printf("%lld\n", sum);
    for (int i = 0; i < n; i++) {
        printf("%d%c", ans[i], (i + 1 == n ? '\n' : ' '));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
