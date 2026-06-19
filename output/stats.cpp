#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cctype>
using namespace std;

// 辅助：打印 vector 等容器
template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) os << ", ";
        os << v[i];
    }
    os << "]";
    return os;
}

int main() {
    // 字符串统计工具 (stats.xu)
    // 功能：统计字符串长度、统计子串出现次数、判断纯数字、提取数字
    
    std::string s = "Hello123World456! 2024";
    std::cout << "待处理字符串: " + s << std::endl;
    
    // ──────────── 1. 统计字符串长度 ────────────
    std::cout << "" << std::endl;
    std::cout << "=== 1. 字符串长度 ===" << std::endl;
    auto 长度 = s.length();
    std::cout << 长度 << std::endl;
    
    // ──────────── 2. 统计子串出现次数 ────────────
    std::cout << "" << std::endl;
    std::cout << "=== 2. 统计 'o' 出现次数 ===" << std::endl;
    std::string 目标 = "o";
    auto 原长 = s.length();
    auto 新串 = [&]{std::string _s=s;size_t _i;while((_i=_s.find(目标))!=std::string::npos){_s.replace(_i,std::string(目标).size(),"");}return _s;}();
    auto 新长 = 新串.length();
    auto 目标长 = 目标.length();
    auto 次数 = (原长 - 新长) / 目标长;
    std::cout << 次数 << std::endl;
    
    // ──────────── 3. 判断是否为纯数字 ────────────
    std::cout << "" << std::endl;
    std::cout << "=== 3. 是否纯数字 ===" << std::endl;
    // 方法：逐个删除所有数字字符0-9，看剩余是否为空
    auto temp = [&]{std::string _s=s;size_t _i;while((_i=_s.find("0"))!=std::string::npos){_s.replace(_i,std::string("0").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("1"))!=std::string::npos){_s.replace(_i,std::string("1").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("2"))!=std::string::npos){_s.replace(_i,std::string("2").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("3"))!=std::string::npos){_s.replace(_i,std::string("3").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("4"))!=std::string::npos){_s.replace(_i,std::string("4").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("5"))!=std::string::npos){_s.replace(_i,std::string("5").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("6"))!=std::string::npos){_s.replace(_i,std::string("6").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("7"))!=std::string::npos){_s.replace(_i,std::string("7").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("8"))!=std::string::npos){_s.replace(_i,std::string("8").size(),"");}return _s;}();
    temp = [&]{std::string _s=temp;size_t _i;while((_i=_s.find("9"))!=std::string::npos){_s.replace(_i,std::string("9").size(),"");}return _s;}();
    if (temp.length() == 0) {
        std::cout << s + " 是纯数字" << std::endl;
    }
    else {
        std::cout << s + " 不是纯数字" << std::endl;
    }
    
    // 验证：纯数字串
    std::string s2 = "2024";
    auto temp2 = [&]{std::string _s=s2;size_t _i;while((_i=_s.find("0"))!=std::string::npos){_s.replace(_i,std::string("0").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("1"))!=std::string::npos){_s.replace(_i,std::string("1").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("2"))!=std::string::npos){_s.replace(_i,std::string("2").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("3"))!=std::string::npos){_s.replace(_i,std::string("3").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("4"))!=std::string::npos){_s.replace(_i,std::string("4").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("5"))!=std::string::npos){_s.replace(_i,std::string("5").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("6"))!=std::string::npos){_s.replace(_i,std::string("6").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("7"))!=std::string::npos){_s.replace(_i,std::string("7").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("8"))!=std::string::npos){_s.replace(_i,std::string("8").size(),"");}return _s;}();
    temp2 = [&]{std::string _s=temp2;size_t _i;while((_i=_s.find("9"))!=std::string::npos){_s.replace(_i,std::string("9").size(),"");}return _s;}();
    if (temp2.length() == 0) {
        std::cout << "2024 是纯数字" << std::endl;
    }
    else {
        std::cout << "2024 不是纯数字" << std::endl;
    }
    
    // ──────────── 4. 提取所有数字字符 ────────────
    std::cout << "" << std::endl;
    std::cout << "=== 4. 提取数字字符 ===" << std::endl;
    // 方法：用 100 作为上限遍历每个字符
    std::string result = "";
    for (int i = 0; i < 100; i++) {
        if (i < s.length()) {
            auto c = s.substr(i, 1);
            if (std::string("0123456789").find(c) != std::string::npos) {
                result = result + c;
            }
        }
    }
    std::cout << result << std::endl;
    
    return 0;
}
