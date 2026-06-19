# 由 .xu 转译生成的 Python 代码
from math import sqrt, floor, ceil, fmod

# 字符串统计工具 (stats.xu)
# 功能：统计字符串长度、统计子串出现次数、判断纯数字、提取数字

s = "Hello123World456! 2024"
print("待处理字符串: " + s)

# ──────────── 1. 统计字符串长度 ────────────
print("")
print("=== 1. 字符串长度 ===")
长度 = len(s)
print(长度)

# ──────────── 2. 统计子串出现次数 ────────────
print("")
print("=== 2. 统计 'o' 出现次数 ===")
目标 = "o"
原长 = len(s)
新串 = s.replace(目标, "")
新长 = len(新串)
目标长 = len(目标)
次数 = (原长 - 新长) / 目标长
print(次数)

# ──────────── 3. 判断是否为纯数字 ────────────
print("")
print("=== 3. 是否纯数字 ===")
# 方法：逐个删除所有数字字符0-9，看剩余是否为空
temp = s.replace("0", "")
temp = temp.replace("1", "")
temp = temp.replace("2", "")
temp = temp.replace("3", "")
temp = temp.replace("4", "")
temp = temp.replace("5", "")
temp = temp.replace("6", "")
temp = temp.replace("7", "")
temp = temp.replace("8", "")
temp = temp.replace("9", "")
if (len(temp) == 0) :
    print(s + " 是纯数字")

else :
    print(s + " 不是纯数字")


# 验证：纯数字串
s2 = "2024"
temp2 = s2.replace("0", "")
temp2 = temp2.replace("1", "")
temp2 = temp2.replace("2", "")
temp2 = temp2.replace("3", "")
temp2 = temp2.replace("4", "")
temp2 = temp2.replace("5", "")
temp2 = temp2.replace("6", "")
temp2 = temp2.replace("7", "")
temp2 = temp2.replace("8", "")
temp2 = temp2.replace("9", "")
if (len(temp2) == 0) :
    print("2024 是纯数字")

else :
    print("2024 不是纯数字")


# ──────────── 4. 提取所有数字字符 ────────────
print("")
print("=== 4. 提取数字字符 ===")
# 方法：用 100 作为上限遍历每个字符
result = ""
for i in range(100) :
    if (i < len(s)) :
        c = s[i:i+1]
        if (c in "0123456789") :
            result = result + c
        
    

print(result)
