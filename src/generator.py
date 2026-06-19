# generator.py - 根据目标语言拼接头文件并输出

import re


def _indent(code, spaces=4):
    """给每行代码添加缩进"""
    lines = code.split("\n")
    indented = "\n".join(" " * spaces + line for line in lines)
    return indented


def _fix_cpp_statements(code):
    """修正 C++ 代码：添加变量类型声明和分号。跟踪已声明的变量，
    避免给后续重新赋值重复添加 auto / std::string。"""
    declared_vars = set()
    lines = []
    for line in code.split("\n"):
        stripped = line.strip()
        indent = line[:len(line) - len(line.lstrip())]

        # 空行保留
        if not stripped:
            lines.append(line)
            continue

        # 转换 # 注释为 C++ 的 // 注释
        if stripped.startswith('#'):
            comment_text = stripped[1:].lstrip()
            lines.append(f'{indent}// {comment_text}')
            continue

        # 跳过纯块标记行
        if stripped in ('{', '}'):
            lines.append(line)
            continue

        # 检测简单赋值模式: var = expr (支持中文变量名)
        m = re.match(r'^(\s*)([^\W\d]\w*)\s*=\s*(.*)', stripped)
        if m:
            var_name = m.group(2)
            value = m.group(3)

            if var_name not in declared_vars:
                # 首次出现：添加类型声明
                if value.lstrip().startswith('"'):
                    line = f'{indent}std::string {var_name} = {value}'
                else:
                    line = f'{indent}auto {var_name} = {value}'
                declared_vars.add(var_name)
            # else: 已有声明，保持原样

        # 添加分号（如果行尾还没有）
        stripped_line = line.rstrip()
        if not stripped_line.endswith(';') and \
           not stripped_line.endswith('{') and \
           not stripped_line.endswith('}') and \
           not stripped_line.endswith(':') and \
           not stripped_line.startswith('#') and \
           stripped_line:
            line = stripped_line + ';'

        lines.append(line)

    return "\n".join(lines)


def generate_output(code, target="cpp"):
    if target == "cpp":
        header = (
            '#include <iostream>\n'
            '#include <fstream>\n'
            '#include <sstream>\n'
            '#include <chrono>\n'
            '#include <ctime>\n'
            '#include <thread>\n'
            '#include <string>\n'
            '#include <vector>\n'
            '#include <algorithm>\n'
            '#include <cmath>\n'
            '#include <cctype>\n'
            '#include <cstdio>\n'
            '#include <cstdlib>\n'
            'using namespace std;\n\n'
            '// 辅助：打印 vector 等容器\n'
            'template<typename T>\n'
            'ostream& operator<<(ostream& os, const vector<T>& v) {\n'
            '    os << "[";\n'
            '    for (size_t i = 0; i < v.size(); ++i) {\n'
            '        if (i) os << ", ";\n'
            '        os << v[i];\n'
            '    }\n'
            '    os << "]";\n'
            '    return os;\n'
            '}\n\n'
        )
        fixed_code = _fix_cpp_statements(code)
        body = (
            'int main() {\n'
            f'{_indent(fixed_code)}\n'
            '    return 0;\n'
            '}\n'
        )
        return header + body

    elif target == "python":
        return ('# 由 .xu 转译生成的 Python 代码\n'
                'import os, datetime, time, json, requests\n'
                'from math import sqrt, floor, ceil, fmod\n\n' + code)

    else:
        raise ValueError(f"不支持的目标语言: {target}")
