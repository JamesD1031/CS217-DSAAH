#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long s;
    if (!(cin >> n)) return 0;
    cin >> s;

    vector<long long> t(n + 1), c(n + 1), T(n + 1), C(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> t[i] >> c[i];
        T[i] = T[i - 1] + t[i];
        C[i] = C[i - 1] + c[i];
    }

    vector<long long> dp(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        long long best = LLONG_MAX;
        for (int j = 0; j < i; j++) {
            long long cur = dp[j] + (s + T[i]) * (C[i] - C[j]) + s * (C[n] - C[i]);
            if (cur < best) best = cur;
        }
        dp[i] = best;
    }

    cout << dp[n] << '\n';

    return 0;
}
