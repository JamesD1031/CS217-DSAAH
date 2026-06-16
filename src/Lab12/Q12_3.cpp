#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Person {
    long long l, r;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        long long F;
        cin >> N >> F;

        vector<Person> P(N);
        for (int i = 0; i < N; ++i) {
            long long L, R;
            cin >> L >> R;
            P[i].l = L;
            P[i].r = R;
            P[i].id = i + 1;
        }

        vector<char> used(N + 10, 0);
        sort(P.begin(), P.end(), [](const Person &a, const Person &b) -> bool {
            if (a.l == b.l) return a.r > b.r;
            return a.l < b.l;
        });

        long long now = F, ans = 0;
        vector<int> order;

        for (int i = 0; i < N; ++i) {
            long long L = P[i].l, R = P[i].r;
            if (L <= now) {
                if (R > now) {
                    ans += (R - L);
                    now = R;
                    used[P[i].id] = 1;
                    order.push_back(P[i].id);
                }
            } else {
                ans += (L - now);
                ans += (R - L);
                now = R;
                used[P[i].id] = 1;
                order.push_back(P[i].id);
            }
        }

        sort(P.begin(), P.end(), [](const Person &a, const Person &b) -> bool {
            return a.r > b.r;
        });

        for (int i = 0; i < N; ++i) {
            if (used[P[i].id]) continue;
            long long L = P[i].l;
            long long R = P[i].r;
            ans += (R - L);
            order.push_back(P[i].id);
        }

        cout << ans << "\n";
        for (int i = 0; i < N; ++i) {
            cout << order[i] << (i + 1 == N ? "\n" : " ");
        }
    }
    return 0;
}