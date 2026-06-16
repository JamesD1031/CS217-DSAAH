#include <stdio.h>
#include <string.h>
#include <algorithm>

typedef unsigned int u32;
typedef unsigned long long u64;

inline u32 next_integer(u32 x) {
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return x;
}

inline unsigned int getByte(u32 x, int byte) {
    return (x >> (byte * 8)) & 0xFF;
}

void radix(const u32 *src, u32 *dst, int n, int byte) {
    unsigned cnt[256];
    std::memset(cnt, 0, sizeof(cnt));
    for (int i = 0; i < n; ++i) {
        ++cnt[getByte(src[i], byte)];
    }

    unsigned r = 0;
    for (int v = 0; v < 256; ++v) {
        unsigned old = cnt[v];
        cnt[v] = r;
        r += old;
    }

    for (int i = 0; i < n; ++i) {
        unsigned k = getByte(src[i], byte);
        dst[cnt[k]] = src[i];
        ++cnt[k];
    }
}

void sort(u32 *a, int n) {
    u32 *temp = new u32[n];
    u32 *from = a;
    u32 *to = temp;

    for (int byte = 0; byte < 4; ++byte) {
        radix(from, to, n, byte);
        std::swap(from, to);
    }

    if (from != a)
        std::memcpy((void *) a, from, n * sizeof(u32));

    delete[] temp;
}

bool output_arr(void *a, u32 size) {
    if (size % 4) {
        return puts("-1"), 0;
    }

    u32 blocks = size / 4;
    u32 *A = (u32 *) a;
    u32 ret = size;
    u32 x = 23333333;
    for (u32 i = 0; i < blocks; i++) {
        ret = ret ^ (A[i] + x);
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
    }

    return printf("%u\n", ret), 1;
}

// ===== header ======

namespace Sorting {
    void init_data(u32 *a, int n, u32 seed) {
        for (int i = 0; i < n; i++) {
            seed = next_integer(seed);
            a[i] = seed;
        }
    }

    void main() {
        int n;
        u32 seed;
        scanf("%d%u", &n, &seed);

        u32 *a = new u32[n];
        init_data(a, n, seed);

        sort(a, n);

        output_arr(a, n * sizeof(u32));
    }
}

int main() {
    int task_id;
    scanf("%d", &task_id);

    switch (task_id) {
        case 1:
            Sorting::main();
            break;
    }

    return 0;
}
