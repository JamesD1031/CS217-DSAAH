# Code Style（以 C/C++ 为准）

说明：这份仓库里早期有一部分 Java 风格内容（仅供参考）。本文件的规范以当前仓库里的 C/C++（尤其是 `.cpp`）代码习惯为基准，适配「课程实验/算法题/短程序」的写法。

---

## 1. 适用范围与目标
- **优先级**：可读性 > 一致性 > 极致“完美”工程化（作业/竞赛代码可接受更紧凑的写法）。
- **一致性原则**：同一个文件内尽量统一（命名风格、缩进、I/O 方式、头文件策略）。

## 2. 代码排版（Formatting）
- **缩进**：统一用 **4 spaces**；不使用 tab。
- **大括号**：统一 **K&R**（左大括号不换行）：
  - `if (...) { ... }`
  - `while (...) { ... }`
  - `struct X { ... };`
- **空格**：
  - 控制关键字后空一格：`if (...)`, `for (...)`, `while (...)`, `switch (...)`
  - 函数名与括号之间不加空格：`solve()`、`gcd(a, b)`
  - 二元运算符两侧保留空格：`a + b`、`l <= r`（允许为了紧凑在极短表达式中略过，但同文件内尽量一致）
  - 逗号后空一格：`int u, v;`
- **指针/引用**：遵循仓库常见写法，把 `*`/`&` 贴近变量名：
  - 推荐：`Node *p`、`i128 &x`
  - 多变量声明避免“星号歧义”：不要写 `Node *a, *b` 或 `Node *a,*b` 混用；建议拆行：`Node *a; Node *b;`
- **单行语句**：允许并常用“早返回/短分支”单行写法，但仅限非常短的语句：
  - `if (!p) return 0;`
  - `if (!(cin >> n)) return 0;`
  - 多条语句不要硬塞一行（例如 `cout << 1 << endl;return 0;` 应拆开）。
- **换行与分段**：
  - `#include` 与 `using` 后可空一行，再进入类型/全局/函数定义。
  - 不同逻辑块之间空一行（如输入、预处理、核心循环、输出）。

## 3. 头文件与命名空间（Includes & Namespace）
- **头文件策略**（二选一，建议按题目复杂度选择）：
  - 快速写题：`#include <bits/stdc++.h>`
  - 更清晰：只包含需要的头（如 `<iostream> <vector> <algorithm> <queue>`）
- `#include` 推荐写成 `#include <iostream>`（带空格、尖括号标准形式）。历史代码里 `#include<iostream>` 也存在，但新代码尽量统一为标准形式。
- **命名空间**：
  - 短程序允许 `using namespace std;`（仓库里多数如此）。
  - 偏“库/模块”的代码（或与 C 头混用较多时）可改用 `std::` 前缀并避免 `using namespace std;`（如 `std::memset`）。
- **I/O 混用**：
  - 如果用 `cin/cout`：建议在 `main()` 开头写 `ios::sync_with_stdio(false); cin.tie(nullptr);`
  - 换行优先用 `'\n'` 或 `"\n"`；只有需要强制刷新时才用 `endl`
  - 如果用 `scanf/printf`：尽量全程使用 C I/O，不与 `cin/cout` 混用。

## 4. 命名规范（Naming）
目标是“读得懂 + 写得快”，遵循仓库现状：描述性变量用驼峰，算法变量可短。

- **变量**：
  - 描述性：`lowerCamelCase`（如 `totalCost`, `bestVal`, `valStack`）
  - 算法/循环常用短名：`i, j, n, m, u, v, l, r, k, ans, cur, pos`
  - 容器：`g/adj/dist/vis/stk/heap` 等短名可用（仓库普遍如此）
- **函数**：两种风格都在仓库中出现，要求“同文件统一”：
  - 推荐默认：`lowerCamelCase`（如 `getHeight`, `rankLess`）
  - 允许：`snake_case`（如 `eval_op`, `eval_tree`, `new_node`），但请在同一文件保持一致
  - `solve()` 作为多测入口函数是常用惯例：`while (t--) solve();`
- **类型**（`struct/class/using`）：`PascalCase`（如 `Node`, `Person`, `Fraction`）
- **常量**：
  - 数组上界：`const int N = ...;` 或 `static const int MAXN = ...;`
  - 业务/枚举常量：可用 `ALL_CAPS`（如 `VAL, NOT, AND`）
- **全局变量**：允许短名，但尽量语义明确（如 `distv`, `root`, `Cnt`）。

## 5. 类型与数值（Types）
- 默认使用 `int`；可能溢出时用 `long long`（必要时 `typedef long long ll;`）。
- 需要更大整数时可用 `__int128_t`，并用别名统一：`using i128 = __int128_t;`。
- 与 `vector::size()` 比较时，如需转 `int`，显式强转：`(int)vec.size()`。

## 6. 数据结构与内存（DS & Memory）
- 默认容器用 `vector`；需要堆用 `priority_queue`（或按题意自写堆也可）。
- 性能敏感或固定上界：允许使用全局/静态数组（如 `int distv[N];`）。
- 树/链表等节点结构：允许用 `new`（仓库常见），短程序可不显式 `delete`（由 OS 回收）；若代码变长/多测大量分配，优先考虑对象池或 `vector<Node>` 存储减少碎片与泄漏风险。

## 7. 控制流与表达（Control Flow）
- `switch` 分支保持缩进与 `break` 完整。
- 避免过深嵌套：优先用早返回/continue 拆分逻辑块。
- `for` 循环条件与步进保持简洁，常见写法：
  - `for (int i = 0; i < n; i++)`
  - `for (int i = 1; i <= n; i++)`

## 8. 注释（Comments）
- 默认“少写注释”：避免解释显而易见的代码。
- 允许在**容易出错/不直观**的地方写 1~2 行注释（`// ...`），仓库里也存在少量中文注释，这类注释应强调“为什么”，不是“做什么”。
- 不使用大段块注释 `/* ... */`（除非题目要求粘贴说明）。

---

## 9. 推荐的 `main()` 模板（可选）
```cpp
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
```
