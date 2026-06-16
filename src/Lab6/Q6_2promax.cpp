#include <algorithm>
#include <cstdio>
#include <vector>
using namespace std;

static const int N = 1000005;

static int a[N];      // 1-based
static int pos[N];    // pos[value] = index
static long long Cnt;

static void solve(int l, int r) {
    if (l >= r) return;

    int pivot = (l + r) >> 1; // 以中点作为阈值
    int p = pivot;

    // 选更短的一侧做“配对交换”，能减少临时容器与排序的开销
    if (pivot - l < r - pivot) {
        // 左侧更短：收集 [l..pivot] 里“应该在右边”的值的位置
        vector<int> lis;
        lis.reserve(pivot - l + 1);
        for (int val = l; val <= pivot; ++val) if (pos[val] >= pivot) lis.push_back(pos[val]);
        sort(lis.begin(), lis.end()); // 从小到大，便于从尾部取最大的下标

        for (int i = l; i <= pivot; ++i) if (a[i] >= pivot && a[i] != i) {
            int x = i;
            int y = lis.back();            // 和右侧一个“应该到左边”的位置配对
            if (a[x] != pivot) lis.pop_back(); // 给“枢轴值”保留一个名额
            int ax = a[x], ay = a[y];
            swap(a[x], a[y]);
            pos[ax] = y; pos[ay] = x;      // 同步位置表
            ++Cnt;
            p = pivot;                     // 分治的切分点
        }
    } else {
        // 右侧更短：收集 [pivot..r] 里“应该在左边”的值的位置
        vector<int> lis;
        lis.reserve(r - pivot + 1);
        for (int val = r; val >= pivot; --val) if (pos[val] <= pivot) lis.push_back(pos[val]);
        sort(lis.begin(), lis.end(), greater<int>()); // 从大到小，便于从尾部取最小的下标

        for (int i = r; i >= pivot; --i) if (a[i] <= pivot && a[i] != i) {
            int x = i;
            int y = lis.back();
            if (a[x] != pivot) lis.pop_back();
            int ax = a[x], ay = a[y];
            swap(a[x], a[y]);
            pos[ax] = y; pos[ay] = x;
            ++Cnt;
            // 和参考实现一致的切分点更新
            p = (x == pivot ? x - 1 : pivot - (a[pivot] > pivot));
        }
    }

    solve(l, p);
    solve(p + 1, r);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        for (int i = 1; i <= n; ++i) {
            scanf("%d", &a[i]);
            pos[a[i]] = i; // 建位置信息
        }
        Cnt = 0;
        solve(1, n);
        printf("%lld\n", Cnt);
    }
    return 0;
}
