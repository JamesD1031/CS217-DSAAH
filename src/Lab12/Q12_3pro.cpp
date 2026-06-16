#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Person {
    int l, r, id;
};

void solve() {
    int n;
    long long f;
    cin >> n >> f;

    vector<Person> up;
    vector<Person> down;
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        int L, R;
        cin >> L >> R;
        sum += (R - L);
        Person p;
        p.l = L;
        p.r = R;
        p.id = i + 1;
        if (L >= f) {
            up.push_back(p);
        } else {
            down.push_back(p);
        }
    }

    sort(up.begin(), up.end(), [](const Person &a, const Person &b) {
        return a.l < b.l;
    });

    sort(down.begin(), down.end(), [](const Person &a, const Person &b) {
        return a.l > b.l;
    });

    vector<int> ans;
    long long cur = f;

    for (int i = 0; i < (int)up.size(); i++) {
        if (up[i].l > cur) {
            sum += (up[i].l - cur);
        }
        ans.push_back(up[i].id);
        cur = up[i].r;
    }

    for (int i = 0; i < (int)down.size(); i++) {
        if (down[i].l > cur) {
            sum += (down[i].l - cur);
        }
        ans.push_back(down[i].id);
        cur = down[i].r;
    }

    cout << sum << "\n";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << " ";
        cout << ans[i];
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}