#include<iostream>
#include<vector>
#include<cstdint>
#include<string>
using namespace std;

enum Op { VAL = 0, NOT, AND, OR, XOR, IMP };

struct Node {
    Op op;
    uint8_t value;
    Node *l;
    Node *r;
};

uint8_t eval_op(Op op, uint8_t a, uint8_t b = 0) {
    switch (op) {
        case VAL: return a;
        case NOT: return !a;
        case AND: return a & b;
        case OR: return a | b;
        case XOR: return a ^ b;
        case IMP: return (!a) | b;
    }
    return 0;
}

static inline uint8_t eval_tree(Node *root) {
    if (!root) return 0;
    vector<Node *> s1, s2;
    s1.push_back(root);
    while (!s1.empty()) {
        Node *node = s1.back();
        s1.pop_back();
        s2.push_back(node);
        if (node->l) s1.push_back(node->l);
        if (node->r) s1.push_back(node->r);
    }
    while (!s2.empty()) {
        Node *node = s2.back();
        s2.pop_back();
        if (node->op == VAL) continue;
        uint8_t val = 0;
        if (node->op == NOT) {
            node->value = eval_op(NOT, node->l->value);
        } else {
            node->value = eval_op(node->op, node->l->value, node->r->value);
        }
    }
    return root->value;
}

int main() {
    int T;
    cin >> T;
    string s;
    while (T--) {
        cin >> s;

        vector<Node *> valStack;
        vector<Op> opStack;
        vector<int> pStack;
        valStack.clear();
        opStack.clear();
        pStack.clear();
        int n = (int) s.length();
        for (int i = 0; i < n; i++) {
            char c = s[i];
            if (c == '(') {
                pStack.push_back((int) valStack.size());
            } else if (c == '0' || c == '1') {
                Node *node = new Node{VAL, (uint8_t) (c - '0'), nullptr, nullptr};
                valStack.push_back(node);
            } else if (c == '!') {
                opStack.push_back(NOT);
            } else if (c == '&') {
                opStack.push_back(AND);
            } else if (c == '|') {
                opStack.push_back(OR);
            } else if (c == '^') {
                opStack.push_back(XOR);
            } else if (c == '-') {
                if (i + 1 < n && s[i + 1] == '>') {
                    opStack.push_back(IMP);
                    ++i;
                }
            } else if (c == ')') {
                int base = pStack.back();
                pStack.pop_back();
                int insVal = (int) valStack.size() - base;
                if (insVal == 1) {
                    Op op = opStack.back();
                    opStack.pop_back();

                    Node *E = valStack.back();
                    valStack.pop_back();

                    Node *node = new Node{op, 0, E, nullptr};
                    valStack.push_back(node);
                } else{
                    Node *B = valStack.back();
                    valStack.pop_back();

                    Op op = opStack.back();
                    opStack.pop_back();

                    Node *A = valStack.back();
                    valStack.pop_back();

                    Node *node = new Node{op, 0, A, B};
                    valStack.push_back(node);
                }
            }
        }
        Node *root = valStack.back();
        uint8_t ans = eval_tree(root);
        cout << (int) ans << "\n";
    }

    return 0;
}
