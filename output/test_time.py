# 由 .xu 转译生成的 Python 代码
import os, datetime, time, json, requests
from math import sqrt, floor, ceil, fmod

# 时间操作测试 - 覆盖所有 5 条时间操作规则

print("=== 时间操作测试 ===")

# 1. 获取当前时间
print("1. 获取当前时间:")
now = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
print(now)

# 2. 获取时间戳
print("2. 获取时间戳:")
ts = time.time()
print(ts)

# 3. 格式化时间（使用时间戳和自定义格式）
print("3. 格式化时间:")
formatted = datetime.datetime.fromtimestamp(ts).strftime("%Y-%m-%d %H:%M:%S")
print(formatted)

# 格式化为仅日期
date_only = datetime.datetime.fromtimestamp(ts).strftime("%Y/%m/%d")
print(date_only)

# 4. 延时（500 毫秒）
print("4. 延时 500 毫秒:")
time.sleep(500 / 1000)
print("延时完成")

# 5. 获取日期
print("5. 获取日期:")
today = datetime.date.today().isoformat()
print(today)

print("=== 测试完成 ===")
