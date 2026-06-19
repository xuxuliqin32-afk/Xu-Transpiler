# 项目 Xu（点序）—— 中文编程语言的"白嫖"转译器

## 项目简介

**Xu**（点序，取"点横竖撇捺，序万物逻辑"之意）是一门**中文编程语言**，但**不是编译器**。

我们的核心策略是 **"白嫖"**：你用中文写逻辑，转译器自动把你的代码变成 C++ 或 Python，白嫖它们的编译优化、运行时生态和第三方库。你只管用中文思考，剩下的交给工具链。

核心原则：
- **极简内核**：转译器只有不到 500 行，只做"正则替换 + 括号深度计数"
- **中文锁定**：一个中文词对应一个底层操作，绝不混淆
- **规则驱动**：语言扩展全靠 JSON 规则文件，不修改转译器内核
- **拒绝复杂编译框架**：不用 Lex/Yacc，不用 AST，只靠 Python 自带的 `re` 和 `json`

## 安装步骤

### 前提条件

- **Python 3.6+**（必选，转译器本身需要）
- **g++**（可选，仅转译到 C++ 并编译运行时需要）

### 安装方式

```bash
# 克隆仓库
git clone https://github.com/your/xu_transpiler.git
cd xu_transpiler

# 无需安装第三方依赖 —— 纯 Python 标准库
```

验证安装：

```bash
python src/main.py tests/test_hello.xu --target python --run
```

## 快速入门

三步运行你的第一个 `.xu` 程序：

### 第一步：创建文件

新建 `hello.xu`，写入：

```
打印 ("你好，世界！")
```

### 第二步：转译

```bash
# 转译为 C++
python src/main.py hello.xu --target cpp

# 或转译为 Python
python src/main.py hello.xu --target python
```

### 第三步：运行

```bash
# 转译并自动运行
python src/main.py hello.xu --target python --run
```

输出：

```
你好，世界！
```

## 语法速查表

| 中文关键词 | 功能 | C++ 映射 | Python 映射 |
|-----------|------|----------|-------------|
| `打印 (值)` | 输出到控制台 | `std::cout << 值 << std::endl;` | `print(值)` |
| `如果 (条件)` | 条件判断 | `if (条件)` | `if 条件:` |
| `否则` | 否则分支 | `else` | `else:` |
| `循环 (初始化; 条件; 增量)` | for 循环 | `for (初始化; 条件; 增量)` | `for 变量 in range(次数)` |
| `开始` | 代码块开始 | `{` | `:` |
| `结束` | 代码块结束 | `}` | （缩进控制） |
| `定义方法 方法名()` | 函数定义 | `void 方法名()` | `def 方法名():` |
| `返回 值` | 返回值 | `return 值;` | `return 值` |

### 代码块规则

- 用 `开始` 和 `结束` 表示代码块的开始和结束
- `开始` 一般放在关键词所在行末尾
- `结束` 单独一行，表示块结束
- 缩进由转译器自动处理，无需手动对齐

## 示例代码

### hello.xu —— 你好，世界！

```
打印 ("你好，世界！")
```

转译后（C++）：

```cpp
#include <iostream>
using namespace std;

int main() {
    std::cout << "你好，世界！" << std::endl;
    return 0;
}
```

### calculator.xu —— 简单计算器

```
定义方法 加法 (a, b) 开始
    返回 a + b
结束

定义方法 主程序 () 开始
    打印 (加法 (3, 4))
    打印 (加法 (10, 20))
结束
```

### if.xu —— 条件分支

```
如果 (100 > 50) 开始
    打印 ("条件成立")
结束
否则 开始
    打印 ("条件不成立")
结束
```

### loop.xu —— 循环

```
循环 (int i = 0; i < 5; i++) 开始
    打印 (i)
结束
```

输出：

```
0
1
2
3
4
```

## 常见问题

### g++ 找不到怎么办？

转译到 C++ 时需要安装 MinGW-w64（Windows）或 GCC（Linux/macOS）。

- **Windows**：下载 [MinGW-w64](https://www.mingw-w64.org/)，安装后将 `bin` 目录加入 PATH
- **Linux**：`sudo apt install g++`
- **macOS**：`xcode-select --install`

如果不想安装 C++ 编译器，直接用 Python 后端：

```bash
python src/main.py hello.xu --target python --run
```

### 如何转译到 Python？

用 `--target python` 即可，无需任何额外依赖。

### 支持哪些平台？

Windows、Linux、macOS 均可运行。只要 Python 3.6+ 能跑的地方就能用。

### 支持中文变量名吗？

支持。C++17 和 Python 3 都允许 Unicode 标识符，中文变量名可以直接用在代码中。

### 和真正的编译器有什么区别？

这不是编译器。我们只做**文本映射**——把中文关键词替换成目标语言的对应代码。不做词法分析、语法树、类型检查等。好处是代码量极小（<500 行），坏处是错误提示比较原始。

## 参与贡献

详见 [CONTRIBUTING.md](CONTRIBUTING.md)。
