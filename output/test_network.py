# 由 .xu 转译生成的 Python 代码
import os, datetime, time, json, requests
from math import sqrt, floor, ceil, fmod

# 网络操作测试 - 覆盖所有 5 条网络操作规则

base = "https://httpbin.org"

print("=== 网络操作测试 ===")

# 1. 请求网页
print("1. 请求网页:")
url = base + "/get" + "?" + "test=hello&n=42"
html = requests.get(url).text
print(html)
print("")

# 2. 获取状态码
print("2. 获取状态码:")
code = requests.get(url).status_code
print(code)
print("")

# 3. 下载文件
print("3. 下载文件:")
open("output/network_test_download.txt", 'wb').write(requests.get(url).content)
print("下载完成")

# 4. 解析 JSON
print("4. 解析 JSON:")
data = json.loads(html)
print(data)
print("")

# 5. 构建 URL
print("5. 构建 URL:")
new_url = base + "/get" + "?" + "name=xu&lang=zh"
print(new_url)
html2 = requests.get(new_url).text
print(html2)

print("=== 测试完成 ===")
