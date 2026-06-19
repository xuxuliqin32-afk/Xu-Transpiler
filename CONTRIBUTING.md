# 参与贡献 — 开发者指南

欢迎参与 Xu 转译器的开发！本文档面向想为项目添加新功能、新规则或修复 Bug 的开发者。

## 项目结构

```
xu_transpiler/
├── src/           # 核心转译器（< 500 行，严禁膨胀）
│   ├── main.py         # 调度中心：参数解析 → 读取 → 解析 → 生成
│   ├── loader.py       # 读取 .xu 文件，返回 (代码, 行号映射表)
│   ├── parser.py       # 核心引擎：正则替换 + 括号深度计数
│   ├── generator.py    # 根据目标语言拼接头文件并输出
│   └── __init__.py
├── rules/         # JSON 规则库（AI 主战场，可以无限扩充）
│   ├── base_cpp.json
│   └── base_python.json
├── stdlib/        # 用 .xu 自身写的标准库（实现自举）
├── tests/         # 测试用例
│   ├── test_hello.xu
│   ├── test_if.xu
│   └── test_loop.xu
├── output/        # 生成的目标代码（.cpp / .py）
├── README.md
├── ARCHITECTURE.md
├── CONTRIBUTING.md
└── TASKS.md
```

### 架构数据流

```
.xu 文件 → loader → parser (正则+深度计数) → generator → 目标代码
                                                      ↓ (--run 模式)
                                                g++ / python
```

## 如何添加新规则

规则库存储在 `rules/` 目录下的 JSON 文件中。规则是 `{正则模式: 替换模板}` 的键值对。

### 添加一条简单规则

编辑对应的规则文件，加入新条目：

```json
{
  "绝对值\\s*\\(([^)]*)\\)": "abs(\\1)",
  "平方根\\s*\\(([^)]*)\\)": "sqrt(\\1)"
}
```

- **键**：正则模式，用于匹配中文表达式
- **值**：替换模板，`\\1`、`\\2` 等引用正则捕获组

### 规则应用顺序

规则按 JSON 中的顺序依次应用（Python 3.7+ 保留插入顺序）。**先匹配具体模式，再匹配通用模式**。例如在 `base_python.json` 中，专用的 `循环 (int i = 0; i < N; i++)` → `for i in range(N)` 规则放在通用的 `循环` → `for` 之前。

### 规则文件的组织

- `base_xxx.json` — 每种目标语言必备的基础规则
- `extended_math.json` — 数学函数扩展规则（V1.5 引入）
- `dependency_map.json` — 依赖名称映射（V1.5 引入）

## 如何添加新目标语言

只需两步：

### 1. 创建规则文件

在 `rules/` 下新建 `base_你的语言.json`，定义所有中文关键词到目标语言的映射。

### 2. 修改 generator.py

在 `generate_output()` 函数中添加一个 `elif` 分支：

```python
def generate_output(code, target="cpp"):
    if target == "cpp":
        ...
    elif target == "你的语言":
        # 拼接目标语言的头文件/包声明
        ...
    else:
        raise ValueError(f"不支持的目标语言: {target}")
```

**无需修改 parser.py** — 所有语言共用同一套解析逻辑。

### 新增语言注意事项

- `开始` → 在 C 系语言中映射为 `{`，在 Python 中映射为 `:`
- `结束` → 在 C 系语言中映射为 `}`，在基于缩进的语言中映射为空
- 循环语法差异大时，可添加专用的正则规则（如 Python 的 `for i in range(N)`）

## 运行测试的方法

### 一键运行所有测试

```bash
# 测试 Python 后端（无需安装编译器）
python src/main.py tests/test_hello.xu --target python --run
python src/main.py tests/test_if.xu --target python --run
python src/main.py tests/test_loop.xu --target python --run

# 测试 C++ 后端（需要 g++）
python src/main.py tests/test_hello.xu --target cpp --run
python src/main.py tests/test_if.xu --target cpp --run
python src/main.py tests/test_loop.xu --target cpp --run
```

### 验证输出文件

转译后生成的 `.cpp` 和 `.py` 文件在 `output/` 目录下，可以直接检查内容是否正确。

### 测试新规则

编辑或新增规则后，创建对应的 `.xu` 测试文件，运行转译并检查输出是否符合预期。

## 贡献流程

1. Fork 本仓库
2. 创建功能分支（`feature/xxx` 或 `fix/xxx`）
3. 提交代码，确保测试全部通过
4. 发起 Pull Request

### 编码规范

- 只用 Python 标准库（`re`、`json`、`os`、`sys`、`subprocess`、`argparse`）
- 核心转译器（`src/`）不超过 500 行
- JSON 规则文件使用 2 空格缩进
- 所有文件编码为 UTF-8
