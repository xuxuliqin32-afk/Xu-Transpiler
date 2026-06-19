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
    // 文件操作测试 - 覆盖所有 8 条文件操作规则
    
    std::cout << "=== 文件操作测试 ===" << std::endl;
    
    // 1. 创建文件并写入内容
    std::cout << "1. 创建并写入文件" << std::endl;
    auto f = [&]{std::ios::openmode _m=std::ios::in;std::string _s=std::string("w");if(_s=="r")_m=std::ios::in;else if(_s=="w")_m=std::ios::out|std::ios::trunc;else if(_s=="a")_m=std::ios::out|std::ios::app;return std::fstream("test_temp.txt",_m);}();
    f << "Hello, World!\n";
    f << "第二行内容\n";
    f.close();
    std::cout << "写入完成" << std::endl;
    
    // 2. 读取文件
    std::cout << "2. 读取文件" << std::endl;
    f = [&]{std::ios::openmode _m=std::ios::in;std::string _s=std::string("r");if(_s=="r")_m=std::ios::in;else if(_s=="w")_m=std::ios::out|std::ios::trunc;else if(_s=="a")_m=std::ios::out|std::ios::app;return std::fstream("test_temp.txt",_m);}();
    auto content = [&]{std::ostringstream _b;_b<<f.rdbuf();return _b.str();}();
    std::cout << content << std::endl;
    f.close();
    
    // 3. 追加内容
    std::cout << "3. 追加内容" << std::endl;
    f = [&]{std::ios::openmode _m=std::ios::in;std::string _s=std::string("a");if(_s=="r")_m=std::ios::in;else if(_s=="w")_m=std::ios::out|std::ios::trunc;else if(_s=="a")_m=std::ios::out|std::ios::app;return std::fstream("test_temp.txt",_m);}();
    f << "追加的第三行\n";
    f.close();
    
    // 再次读取确认追加成功
    f = [&]{std::ios::openmode _m=std::ios::in;std::string _s=std::string("r");if(_s=="r")_m=std::ios::in;else if(_s=="w")_m=std::ios::out|std::ios::trunc;else if(_s=="a")_m=std::ios::out|std::ios::app;return std::fstream("test_temp.txt",_m);}();
    content = [&]{std::ostringstream _b;_b<<f.rdbuf();return _b.str();}();
    std::cout << content << std::endl;
    f.close();
    
    // 4. 判断文件存在
    std::cout << "4. 判断文件存在" << std::endl;
    auto exists = [&]{std::ifstream _t("test_temp.txt");return _t.good();}();
    std::cout << exists << std::endl;
    
    // 5. 重命名文件
    std::cout << "5. 重命名文件" << std::endl;
    rename(std::string("test_temp.txt").c_str(), std::string("test_renamed.txt").c_str());
    
    // 验证重命名
    auto exists_renamed = [&]{std::ifstream _t("test_renamed.txt");return _t.good();}();
    std::cout << exists_renamed << std::endl;
    auto exists_old = [&]{std::ifstream _t("test_temp.txt");return _t.good();}();
    std::cout << exists_old << std::endl;
    
    // 读取重命名后的文件验证内容
    f = [&]{std::ios::openmode _m=std::ios::in;std::string _s=std::string("r");if(_s=="r")_m=std::ios::in;else if(_s=="w")_m=std::ios::out|std::ios::trunc;else if(_s=="a")_m=std::ios::out|std::ios::app;return std::fstream("test_renamed.txt",_m);}();
    content = [&]{std::ostringstream _b;_b<<f.rdbuf();return _b.str();}();
    std::cout << content << std::endl;
    f.close();
    
    // 6. 删除文件
    std::cout << "6. 删除文件" << std::endl;
    remove(std::string("test_renamed.txt").c_str());
    auto exists_after = [&]{std::ifstream _t("test_renamed.txt");return _t.good();}();
    std::cout << exists_after << std::endl;
    
    std::cout << "=== 测试完成 ===" << std::endl;
    
    return 0;
}
