#include<iostream>
#include<climits>
using namespace std;

struct Node {
    int key;
    int cnt;
    int sz;
    Node *p, *l, *r;

    Node(int k, Node *parent) : key(k), cnt(1), sz(1), p(parent), l(nullptr), r(nullptr) {
    }
};

inline int size(Node *node) {
    return node ? node->sz : 0;
}

inline void pull(Node *x) {
    if (x) { x->sz = x->cnt + size(x->l) + size(x->r); }
}

inline void update(Node *x) {
    while (x) {
        pull(x);
        x = x->p;
    }
}

struct BST {
    Node *root = nullptr;

    Node *search(int k) const {
        Node *x = root;
        while (x && x->key != k) x = (k < x->key ? x->l : x->r);
        return x;
    }

    static Node* min(Node *x) {
        while (x && x->l) x = x->l;
        return x;
    }

    static Node* max(Node *x) {
        while (x && x->r) x = x->r;
        return x;
    }

    void insert(int k) {
        if (!root) {
            root = new Node(k, nullptr);
            return;
        }
        Node *x = root;
        Node *y = nullptr;
        while (x) {
            y = x;
            if (k == x->key) {
                x->cnt++;
                update(x);
                return;
            }
            x = (k < x->key ? x->l : x->r);
        }
        Node *z = new Node(k, y);
        if (k < y->key) y->l = z;
        else y->r = z;
        update(y);
    }

    void erase(int k) {
        Node *z = search(k);
        if (!z) return;
        if (z->cnt > 1) {
            z->cnt--;
            update(z);
            return;
        }
        if (!z->l) {
            Node *parent = z->p;
            transplant(z, z->r);
            if (parent) update(parent);
            delete z;
        } else if (!z->r) {
            Node *parent = z->p;
            transplant(z, z->l);
            if (parent) update(parent);
            delete z;
        } else {
            Node *y = min(z->r);
            Node *parent2 = y->p;
            if (y->p != z) {
                transplant(y, y->r);
                if (parent2) update(parent2);
                y->r = z->r;
                y->r->p = y;
            }
            transplant(z, y);
            y->l = z->l;
            y->l->p = y;
            pull(y);
            update(y);
            delete z;
        }
    }

    int count(int x) const {
        int ans = 0;
        Node *cur = root;
        while (cur) {
            if (x <= cur->key) {
                cur = cur->l;
            } else {
                ans += size(cur->l) + cur->cnt;
                cur = cur->r;
            }
        }
        return ans;
    }

    int kth(int k) const {
        Node *cur = root;
        while (cur) {
            int L = size(cur->l);
            if (k <= L) {
                cur = cur->l;
            } else if (k <= L + cur->cnt) {
                return cur->key;
            } else {
                k -= L + cur->cnt;
                cur = cur->r;
            }
        }
        return -1;
    }

    int pre(int x) const {
        int ans = INT_MIN;
        Node* cur = root;
        while (cur) {
            if (cur->key < x){ ans = cur->key;cur = cur->r;}
            else cur = cur->l;
        }
        return ans;
    }

    int suc(int x) const {
        int ans = INT_MAX;
        Node* cur = root;
        while (cur) {
            if (cur->key > x){ ans = cur->key;cur = cur->l;}
            else cur = cur->r;
        }
        return ans;
    }

    void transplant(Node *u, Node *v) {
        Node *up = u->p;
        if (!u->p) root = v;
        else if (u == u->p->l) u->p->l = v;
        else u->p->r = v;
        if (v) v->p = up;
    }
};

int main() {
    int n;
    if (!(cin >> n)) return 0;
    BST T;

    while (n--) {
        int op, x;
        cin >> op >> x;
        switch (op) {
            case 1: T.insert(x); break;
            case 2: T.erase(x); break;
            case 3: cout << T.count(x)+1 << '\n'; break;
            case 4: cout << T.kth(x) << '\n'; break;
            case 5: cout << T.pre(x) << '\n'; break;
            case 6: cout << T.suc(x) << '\n'; break;
        }
    }
    return 0;
}
