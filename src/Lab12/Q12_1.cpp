#include<iostream>
#include<vector>
using namespace std;

long long cost(long long w) {
    return (w + 2) / 3;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);

    int n;
    long long s;
    cin >> n >> s;
    vector<long long> w(n);
    vector<long long> costs;
    for (int i = 0; i < n; i++) {
        cin >> w[i];
        costs.push_back(cost(w[i]));
    }
    if (s == 1) {
        cout << 1 << endl;return 0;
    }
    if (n <= 2) {
        long long ans = min<long long>(n, s);
        cout << ans << endl;return 0;
    }
    sort(w.begin(), w.end());
    long long m = s - 2, base = 0, r1 = 0, r2 = 0;
    int inner = 0;
    int limit = n - 2;
    for (int i = 0; i < limit; i++) {
        base += w[i]/3;
        long long r = w[i]%3;
        if (r == 1) r1++;
        else if (r == 2) r2++;

        long long pair = min(r1, r2);
        long long l1 = r1 - pair;
        long long l2 = r2 - pair;
        long long need = pair + l2 + (l1+1)/2;

        if (base + need > m ) break;
        inner++;
    }

    int ans = inner + 2;
    cout << ans << endl;
    return 0;
}
