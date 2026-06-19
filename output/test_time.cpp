#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <ctime>
#include <thread>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdio>
#include <cstdlib>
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
    // 时间操作测试 - 覆盖所有 5 条时间操作规则
    
    std::cout << "=== 时间操作测试 ===" << std::endl;
    
    // 1. 获取当前时间
    std::cout << "1. 获取当前时间:" << std::endl;
    auto now = [&]{auto _n=std::chrono::system_clock::now();std::time_t _t=std::chrono::system_clock::to_time_t(_n);char _b[64];std::strftime(_b,sizeof(_b),"%Y-%m-%d %H:%M:%S",std::localtime(&_t));return std::string(_b);}();
    std::cout << now << std::endl;
    
    // 2. 获取时间戳
    std::cout << "2. 获取时间戳:" << std::endl;
    auto ts = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    std::cout << ts << std::endl;
    
    // 3. 格式化时间（使用时间戳和自定义格式）
    std::cout << "3. 格式化时间:" << std::endl;
    auto formatted = [&]{std::time_t _t=std::chrono::system_clock::to_time_t(std::chrono::system_clock::from_time_t(0)+std::chrono::seconds((long long)(ts)));char _b[64];std::strftime(_b,sizeof(_b),"%Y-%m-%d %H:%M:%S",std::localtime(&_t));return std::string(_b);}();
    std::cout << formatted << std::endl;
    
    // 格式化为仅日期
    auto date_only = [&]{std::time_t _t=std::chrono::system_clock::to_time_t(std::chrono::system_clock::from_time_t(0)+std::chrono::seconds((long long)(ts)));char _b[64];std::strftime(_b,sizeof(_b),"%Y/%m/%d",std::localtime(&_t));return std::string(_b);}();
    std::cout << date_only << std::endl;
    
    // 4. 延时（500 毫秒）
    std::cout << "4. 延时 500 毫秒:" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds((long long)(500)));
    std::cout << "延时完成" << std::endl;
    
    // 5. 获取日期
    std::cout << "5. 获取日期:" << std::endl;
    auto today = [&]{std::time_t _t=std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());char _b[16];std::strftime(_b,sizeof(_b),"%Y-%m-%d",std::localtime(&_t));return std::string(_b);}();
    std::cout << today << std::endl;
    
    std::cout << "=== 测试完成 ===" << std::endl;
    
    return 0;
}
