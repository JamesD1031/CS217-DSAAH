#include <iostream>
using namespace std;

struct Node {
    int key,cnt,height,size;
    Node *left,*right;

    Node(int k) : key(k), cnt(1), height(0), size(1), left(nullptr), right(nullptr) {
    }
};

Node *root = nullptr;

int getHeight(Node *p) {
    return p ? p->height : -1;
}

int getSize(Node *p) {
    return p ? p->size : 0;
}

void pull(Node *p) {
    if (!p) return;
    p->height = max(getHeight(p->left), getHeight(p->right)) + 1;
    p->size = getSize(p->left) + getSize(p->right) + p->cnt;
}

int getBalance(Node *p) {
    if (!p) return 0;
    return getHeight(p->left) - getHeight(p->right);
}

Node *rright(Node *y) {
    Node *x = y->left;
    Node *t2 = x->right;
    x->right = y;
    y->left = t2;
    pull(y);
    pull(x);
    return x;
}

Node *rleft(Node *x) {
    Node *y = x->right;
    Node *t2 = y->left;
    y->left = x;
    x->right = t2;
    pull(x);
    pull(y);
    return y;
}

Node *rebalance(Node *p) {
    if (!p) return p;
    pull(p);
    int bf = getBalance(p);
    if (bf > 1) {
        if (getBalance(p->left) >= 0) return rright(p);
        p->left = rleft(p->left);
        return rright(p);
    }
    if (bf < -1) {
        if (getBalance(p->right) <= 0) return rleft(p);
        p->right = rright(p->right);
        return rleft(p);
    }
    return p;
}

Node *insert(Node *p, int x) {
    if (!p) return new Node(x);
    if (x < p->key) p->left = insert(p->left, x);
    else if (x > p->key) p->right = insert(p->right, x);
    else {
        p->cnt++;
        pull(p);
        return p;
    }
    return rebalance(p);
}

Node *min(Node *p) {
    while (p && p->left) p = p->left;
    return p;
}

Node *erase(Node *p, int x) {
    if (!p) return nullptr;
    if (x < p->key) p->left = erase(p->left, x);
    else if (x > p->key) p->right = erase(p->right, x);
    else {
        if (p->cnt > 1) {
            p->cnt--;
            pull(p);
            return p;
        }
        if (!p->left || !p->right) {
            Node *child = p->left ? p->left : p->right;
            return child;
        } else {
            Node *succ = min(p->right);
            p->key = succ->key;
            p->cnt = succ->cnt;
            succ->cnt = 1;
            p->right = erase(p->right, p->key);
        }
    }
    return rebalance(p);
}


int rankLess(Node *p, int x) {
    if (!p) return 0;
    if (x <= p->key) return rankLess(p->left, x);
    return getSize(p->left) + p->cnt + rankLess(p->right, x);
}


int kth(Node *p, int k) {
    int leftSize = getSize(p->left);
    if (k <= leftSize) return kth(p->left, k);
    if (k <= leftSize + p->cnt) return p->key;
    return kth(p->right, k - leftSize - p->cnt);
}

int pre(int x) {
    Node *p = root;
    int ans = 0;
    while (p) {
        if (x <= p->key) p = p->left;
        else {
            ans = p->key;
            p = p->right;
        }
    }
    return ans;
}

int suc(int x) {
    Node *p = root;
    int ans = 0;
    while (p) {
        if (x >= p->key) p = p->right;
        else {
            ans = p->key;
            p = p->left;
        }
    }
    return ans;
}

void dfs(Node *p, uint32_t &idx, uint64_t &sum) {
    if (!p) return;
    sum += (idx ^ (uint32_t) abs(p->key));
    idx++;
    dfs(p->left, idx, sum);
    dfs(p->right, idx, sum);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    while (n--) {
        int opt, x;
        cin >> opt >> x;
        switch (opt) {
            case 1:
                root = insert(root, x);
                break;
            case 2:
                root = erase(root, x);
                break;
            case 3:
                cout << rankLess(root, x) + 1 << '\n';
                break;
            case 4:
                cout << kth(root, x) << '\n';
                break;
            case 5:
                cout << pre(x) << '\n';
                break;
            case 6:
                cout << suc(x) << '\n';
                break;
        }
    }

    uint32_t idx = 1;
    uint64_t sum = 0;
    dfs(root, idx, sum);
    uint32_t checksum = (uint32_t) (sum & 0xffffffffu);
    cout << checksum << '\n';

    return 0;
}
