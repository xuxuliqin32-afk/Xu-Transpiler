"""
parser.py - 核心替换引擎
职责：
  - 加载规则库（rules/base_{target}.json）
  - 用"括号深度计数"处理 开始/结束 嵌套
  - 按规则顺序做正则替换
"""

import re
import json


def load_rules(target):
    """读取 rules/base_{target}.json，返回 {正则模式: 替换模板} 字典"""
    path = f"rules/base_{target}.json"
    with open(path, "r", encoding="utf-8") as f:
        rules = json.load(f)
    return rules


def parse_code(code, target):
    """
    将 .xu 源码转译为目标语言代码字符串。

    参数:
        code: str — .xu 源码
        target: str — 'cpp' 或 'python'

    返回:
        str — 替换后的目标代码

    抛出:
        Exception — 如果开始/结束不匹配
    """
    rules = load_rules(target)
    lines = code.split("\n")
    depth = 0
    output_lines = []

    for line in lines:
        raw = line
        line = line.strip()

        # 空行直接保留
        if not line:
            output_lines.append("")
            continue

        # b. 统计"开始"和"结束"出现次数
        start_count = line.count("开始")
        end_count = line.count("结束")

        # c. 确定缩进级别：
        #    - 含"结束"的行在闭合块层级缩进（当前 depth 减去结束数）
        #    - 其他行（含"开始"或纯内容）在当前层级缩进
        if end_count > 0:
            indent_level = max(0, depth - end_count)
        else:
            indent_level = depth
        indent = "    " * indent_level

        # d. 更新深度（先加后减，影响后续行）
        depth += start_count
        depth -= end_count

        # e. 遍历规则字典，对每个键做 re.sub
        for pattern, repl in rules.items():
            line = re.sub(pattern, repl, line)

        # g. 兜底替换：确保残留的"开始"/"结束"被转为块标记
        line = line.replace("开始", "{")
        line = line.replace("结束", "}")

        output_lines.append(indent + line)

    # 循环结束后校验配对
    if depth != 0:
        raise Exception(
            "错误：代码块开始/结束不匹配，请检查是否有未配对的「开始」或「结束」"
        )

    return "\n".join(output_lines)
