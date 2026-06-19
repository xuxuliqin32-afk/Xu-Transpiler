import sys
import os
import re
import subprocess
import argparse
from loader import load_xu_file
from parser import parse_code
from generator import generate_output


def extract_line_number(stderr_text):
    """从 g++ 错误信息中提取第一个行号"""
    match = re.search(r":(\d+):", stderr_text)
    if match:
        return int(match.group(1))
    return None


def run_cpp(base_name, out_dir):
    """编译并运行生成的 C++ 文件"""
    cpp_path = os.path.join(out_dir, base_name + ".cpp")
    is_windows = sys.platform.startswith("win")
    exe_name = base_name + (".exe" if is_windows else "")
    exe_path = os.path.join(out_dir, exe_name)

    print(f"[..] 编译 {cpp_path} ...")

    # 尝试用平台兼容的方式调用 g++
    gpp_cmd = "g++"
    # 尝试几种编译命令形式（不同环境对路径处理方式不同）
    compile_cmds = [
        [gpp_cmd, "-std=c++17", cpp_path, "-o", exe_path],
    ]

    # Windows 环境下通过 cmd.exe 调用更可靠
    if is_windows:
        compile_cmds.append(
            ["cmd.exe", "/c",
             f'g++ -std=c++17 "{cpp_path}" -o "{exe_path}"']
        )
        compile_cmds.append(
            ["cmd.exe", "/c",
             f'g++ -std=c++17 "{os.path.abspath(cpp_path)}" -o "{os.path.abspath(exe_path)}"']
        )

    compile_result = None
    for cmd in compile_cmds:
        compile_result = subprocess.run(
            cmd, capture_output=True, text=True, encoding="utf-8", errors="replace"
        )
        if compile_result.returncode == 0:
            break

    if compile_result.returncode != 0:
        # 尝试获取错误输出（Windows g++ 可能输出到不同流）
        err_text = compile_result.stderr.strip() or compile_result.stdout.strip()
        if not err_text:
            err_text = "未知错误（请确认已安装 MinGW-w64 且 g++ 可正常使用）"

        err_lines = err_text.split("\n")[:3]
        short_err = "\n".join(err_lines)
        line_no = extract_line_number(err_text)

        if line_no is not None:
            xu_line = max(1, line_no - 2)
            print(f"[错误] 编译失败！请检查 .xu 文件第 {xu_line} 行附近", file=sys.stderr)
        else:
            print(f"[错误] 编译失败，无法定位行号", file=sys.stderr)

        print(f"[错误] 编译器输出：\n{short_err}", file=sys.stderr)
        sys.exit(1)

    # 编译成功，运行
    print(f"[OK] 编译成功，正在运行 ...")
    print("-" * 40)
    run_result = subprocess.run(
        [exe_path] if not is_windows else ["cmd.exe", "/c", exe_path],
        capture_output=True, text=True, encoding="utf-8", errors="replace"
    )
    print(run_result.stdout, end="")
    if run_result.stderr:
        print(run_result.stderr, end="", file=sys.stderr)
    print("-" * 40)
    print(f"[OK] 程序运行完毕（返回码 {run_result.returncode}）")


def run_python(base_name, out_dir):
    """直接运行生成的 Python 文件"""
    py_path = os.path.join(out_dir, base_name + ".py")

    print(f"[..] 运行 {py_path} ...")
    print("-" * 40)
    run_result = subprocess.run(
        [sys.executable, py_path],
        capture_output=True, text=True, encoding="utf-8"
    )
    print(run_result.stdout, end="")
    if run_result.stderr:
        print(run_result.stderr, end="", file=sys.stderr)
    print("-" * 40)
    print(f"[OK] 程序运行完毕（返回码 {run_result.returncode}）")


def main():
    parser = argparse.ArgumentParser(description=".xu 中文语言转译器")
    parser.add_argument('file', help='要转译的 .xu 文件')
    parser.add_argument('--target', default='cpp', choices=['cpp', 'python'], help='目标语言')
    parser.add_argument('--run', action='store_true', help='转译后立即编译运行')
    args = parser.parse_args()

    print(f"[OK] 收到任务：转译 {args.file} 为 {args.target}")

    try:
        # a. 读取 .xu 文件
        code, line_map = load_xu_file(args.file)
        print(f"[OK] 读取 {len(line_map)} 行")

        # b. 解析转译
        parsed_code = parse_code(code, args.target)

        # c. 生成目标代码（拼接头文件等）
        final_code = generate_output(parsed_code, args.target)

        # d. 确保 output/ 目录存在
        out_dir = "output"
        os.makedirs(out_dir, exist_ok=True)

        # e. 生成输出文件名
        base_name = os.path.splitext(os.path.basename(args.file))[0]
        ext = ".cpp" if args.target == "cpp" else ".py"
        out_path = os.path.join(out_dir, base_name + ext)

        # f. 写入输出文件
        with open(out_path, "w", encoding="utf-8") as f:
            f.write(final_code)

        # g. 打印成功信息
        print(f"[OK] 转译成功！生成文件: {out_path}")

        # h. --run 处理
        if args.run:
            if args.target == "cpp":
                run_cpp(base_name, out_dir)
            elif args.target == "python":
                run_python(base_name, out_dir)

    except Exception as e:
        print(f"[错误] {e}", file=sys.stderr)
        sys.exit(1)


if __name__ == '__main__':
    main()
