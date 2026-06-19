# loader.py - 负责读取 .xu 文件并记录行号
def load_xu_file(filepath):
    """返回 (原始代码字符串, 行号映射表)"""
    with open(filepath, 'r', encoding='utf-8') as f:
        lines = f.readlines()
    # 简单映射：每行序号（从1开始）
    line_map = {i+1: i+1 for i in range(len(lines))}
    return ''.join(lines), line_map