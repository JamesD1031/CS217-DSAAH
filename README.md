# CS217-DSAAH 课程资料整理

本仓库整理自本地课程文件夹 `CS217 DSAAH`，用于保存 CS217 / DSAAH 课程相关的讲义、Lab 资料、参考题面和实验代码。仓库中只保留课程学习与复现需要的文件；本地环境、IDE 配置、虚拟环境、缓存、编译产物等不会上传。

## 目录结构

```text
.
├── lectures/          # 课程讲义、补充讲义与课堂资料 PDF
├── labs/
│   ├── handouts/      # Lab 题面 / 说明
│   └── solutions/     # Lab 参考解答 PDF
├── src/               # Lab 与练习代码源文件
├── docs/              # 代码风格等说明文档
└── references/        # 额外题面或参考资料
```

## 内容概览

- `lectures/`：17 份课程讲义与补充资料，包括 asymptotic notation、divide and conquer、heapsort、quicksort、linear-time sorting、BST、AVL、DP、greedy、graph、DFS、MST 等主题。
- `labs/handouts/`：Lab 题面 / 说明文件。
- `labs/solutions/`：Lab 1 到 Lab 15 的参考解答 PDF。
- `src/`：Java、C++、Python 源代码，按 Lab 编号保留原有结构。
- `docs/Code Style.md`：课程代码风格整理。
- `references/`：额外题面，例如 Hydro 上的 quick sort 题面。

## 如何在新电脑复现

克隆仓库即可得到已整理好的课程文件：

```bash
git clone https://github.com/JamesD1031/CS217-DSAAH.git
cd CS217-DSAAH
```

阅读资料只需要 PDF 阅读器。运行代码时按语言安装对应工具链：

- Java：建议 JDK 17 或更新版本。
- C++：建议支持 C++17 的 `g++` / `clang++`。
- Python：建议 Python 3。

示例：

```bash
# 编译并运行 C++ 文件
clang++ -std=c++17 src/Lab14/Q14_1.cpp -o /tmp/q14_1
/tmp/q14_1

# 编译并运行 Java 文件
javac src/Lab2/Q2_1.java
java -cp src/Lab2 Q2_1

# 运行 Python 文件
python3 src/Lab1/Q1.1.py
```

## 未上传的本地文件

以下文件属于本地环境或可再生成内容，已通过 `.gitignore` 排除：

- `.venv/`、`venv/`、`env/`
- `.idea/`、`.vscode/`、`*.iml`
- `.tmp/`、PDF 文本抽取缓存
- `.DS_Store`
- `out/`、`build/`、`cmake-build-*`
- `*.class`、`*.o`、无源码意义的本地编译产物

这样处理后，仓库保留课程资料和源码本身；换一台电脑 clone 后，可以重新阅读、编译和运行代码，而不会依赖当前机器上的 IDE 或虚拟环境。
