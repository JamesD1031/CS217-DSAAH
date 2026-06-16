#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(2 * n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) a[i + n] = a[i];

    vector<int> prefix(2 * n + 1);
    for (int i = 1; i <= 2 * n; i++) prefix[i] = prefix[i - 1] + a[i];

    auto sum = [&](int l, int r) {
        return prefix[r] - prefix[l - 1];
    };

    const int INF = 1e9;

    vector<vector<int>> minDp(2 * n + 2, vector<int>(2 * n + 2, 0));
    vector<vector<int>> maxDp(2 * n + 2, vector<int>(2 * n + 2, 0));

    for (int len = 2; len <= n; len++) {
        for (int i = 1; i + len - 1 <= 2 * n; i++) {
            int j = i + len - 1;
            minDp[i][j] = INF;
            maxDp[i][j] = -INF;
            int s = sum(i, j);
            for (int k = i; k < j; k++) {
                int mn = minDp[i][k] + minDp[k + 1][j] + s;
                int mx = maxDp[i][k] + maxDp[k + 1][j] + s;
                if (mn < minDp[i][j]) minDp[i][j] = mn;
                if (mx > maxDp[i][j]) maxDp[i][j] = mx;
            }
        }
    }

    int min = INF;
    int max = -INF;
    for (int i = 1; i <= n; i++) {
        int j = i + n - 1;
        if (minDp[i][j] < min) min = minDp[i][j];
        if (maxDp[i][j] > max) max = maxDp[i][j];
    }

    cout << min << '\n';
    cout << max << '\n';

    return 0;
}
