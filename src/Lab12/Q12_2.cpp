#include<iostream>
using namespace std;

struct Group {
    int f;
    long long cnt;
};

void solve() {
    int n;
    long long k;
    cin >> n >> k;
    vector<Group> g;
    for (int i = 0; i < n; i++) {
        int c, w, f;
        cin >> c >> w >> f;
        g.push_back({f, (long long) c * w});
    }

    sort(g.begin(), g.end(), [&](const Group &a, const Group &b) {
        return a.f > b.f;
    });

    long long sum = 0, cur = 0;
    for (auto &i: g) {
        long long kth, rem = cur % k;
        if (rem == 0) kth = cur;
        else kth = cur + (k - rem);

        if (kth >= cur + i.cnt) {
            cur += i.cnt;
            continue;
        }

        long long last = cur + i.cnt - 1;
        long long count = (last - kth) / k + 1;
        sum += count * i.f;
        cur += i.cnt;
    }
    cout << sum << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (cin >> t) while (t--) solve();
    return 0;
}
