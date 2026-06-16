#include<iostream>
using namespace std;

struct Flight {
    int a, b;
};

struct MinHeapInt {
    vector<int> v;
    bool empty() const { return v.empty(); }

    int top() const { return v[0]; }

    void push(int x) {
        v.push_back(x);
        int i = (int) v.size() - 1;
        while (i > 0) {
            int pair = (i - 1) / 2;
            if (v[pair] <= v[i]) break;
            swap(v[pair], v[i]);
            i = pair;
        }
    }

    void pop() {
        v[0] = v.back();
        v.pop_back();
        int n = (int) v.size(), i = 0;
        while (true) {
            int l = i * 2 + 1, r = i * 2 + 2;
            int smallest = i;
            if (l < n && v[l] < v[smallest]) smallest = l;
            if (r < n && v[r] < v[smallest]) smallest = r;
            if (smallest == i) break;
            swap(v[i], v[smallest]);
            i = smallest;
        }
    }
};

struct MinHeapPair {
    vector<pair<int, int> > v;

    bool empty() const { return v.empty(); };
    pair<int, int> top() const { return v[0]; };

    void push(pair<int, int> x) {
        v.push_back(x);
        int i = (int) v.size() - 1;
        while (i > 0) {
            int pair = (i - 1) / 2;
            if (v[pair].first <= v[i].first) break;
            swap(v[pair], v[i]);
            i = pair;
        }
    }

    void pop() {
        v[0] = v.back();
        v.pop_back();
        int n = (int) v.size(), i = 0;
        while (true) {
            int l = i * 2 + 1, r = i * 2 + 2;
            int smallest = i;
            if (l < n && v[l].first < v[smallest].first) smallest = l;
            if (r < n && v[r].first < v[smallest].first) smallest = r;
            if (smallest == i) break;
            swap(v[i], v[smallest]);
            i = smallest;
        }
    }
};

vector<long long> bridges(vector<Flight> flights, int n) {
    sort(flights.begin(), flights.end(), [](const Flight &a, const Flight &b) { return a.a < b.a; });
    MinHeapInt free;
    for (int i = 1; i <= n; ++i) { free.push(i); }

    MinHeapPair busy;
    vector<long long> res(n + 1, 0);

    for (auto flight: flights) {
        while (!busy.empty() && busy.top().first <= flight.a) {
            int gate = busy.top().second;
            busy.pop();
            free.push(gate);
        }
        if (!free.empty()) {
            int gate = free.top();
            free.pop();
            ++res[gate];
            busy.push({flight.b, gate});
        }
    }

    vector<long long> fsum(n + 1, 0);
    for (int i = 1; i <= n; ++i) fsum[i] = fsum[i - 1] + res[i];
    return fsum;
}

int main() {
    int n, m1, m2;
    cin >> n >> m1 >> m2;
    vector<Flight> dom(m1), intl(m2);
    for (int i = 0; i < m1; i++) cin >> dom[i].a >> dom[i].b;
    for (int i = 0; i < m2; i++) cin >> intl[i].a >> intl[i].b;

    auto f = bridges(dom, n);
    auto g = bridges(intl, n);

    long long ans = 0;
    for (int i = 0; i <= n; i++) {
        ans = max(ans, f[i] + g[n-i]);
    }
    cout << ans << endl;
    return 0;
}