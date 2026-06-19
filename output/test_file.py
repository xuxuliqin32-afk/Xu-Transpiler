# 由 .xu 转译生成的 Python 代码
import os, datetime, time, json, requests
from math import sqrt, floor, ceil, fmod

# 文件操作测试 - 覆盖所有 8 条文件操作规则

print("=== 文件操作测试 ===")

# 1. 创建文件并写入内容
print("1. 创建并写入文件")
f = open("test_temp.txt", "w", encoding='utf-8')
f.write("Hello, World!\n")
f.write("第二行内容\n")
f.close()
print("写入完成")

# 2. 读取文件
print("2. 读取文件")
f = open("test_temp.txt", "r", encoding='utf-8')
content = f.read()
print(content)
f.close()

# 3. 追加内容
print("3. 追加内容")
f = open("test_temp.txt", "a", encoding='utf-8')
f.write("追加的第三行\n")
f.close()

# 再次读取确认追加成功
f = open("test_temp.txt", "r", encoding='utf-8')
content = f.read()
print(content)
f.close()

# 4. 判断文件存在
print("4. 判断文件存在")
exists = os.path.exists("test_temp.txt")
print(exists)

# 5. 重命名文件
print("5. 重命名文件")
os.rename("test_temp.txt", "test_renamed.txt")

# 验证重命名
exists_renamed = os.path.exists("test_renamed.txt")
print(exists_renamed)
exists_old = os.path.exists("test_temp.txt")
print(exists_old)

# 读取重命名后的文件验证内容
f = open("test_renamed.txt", "r", encoding='utf-8')
content = f.read()
print(content)
f.close()

# 6. 删除文件
print("6. 删除文件")
os.remove("test_renamed.txt")
exists_after = os.path.exists("test_renamed.txt")
print(exists_after)

print("=== 测试完成 ===")
