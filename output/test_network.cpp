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
    // 网络操作测试 - 覆盖所有 5 条网络操作规则
    
    std::string base = "https://httpbin.org";
    
    std::cout << "=== 网络操作测试 ===" << std::endl;
    
    // 1. 请求网页
    std::cout << "1. 请求网页:" << std::endl;
    auto url = std::string(base + "/get")+"?"+std::string("test=hello&n=42");
    auto html = [&]{std::string _r;char _b[4096];std::string _c=std::string("curl -s \"")+std::string(url)+std::string("\" 2>&1");FILE* _f=popen(_c.c_str(),"r");if(_f){while(fgets(_b,sizeof(_b),_f))_r+=_b;pclose(_f);}return _r;}();
    std::cout << html << std::endl;
    std::cout << "" << std::endl;
    
    // 2. 获取状态码
    std::cout << "2. 获取状态码:" << std::endl;
    auto code = [&]{char _b[16];std::string _c=std::string("curl -s -o NUL -w \"%{http_code}\" \"")+std::string(url)+std::string("\" 2>&1");FILE* _f=popen(_c.c_str(),"r");int _s=0;if(_f){if(fgets(_b,sizeof(_b),_f))_s=atoi(_b);pclose(_f);}return _s;}();
    std::cout << code << std::endl;
    std::cout << "" << std::endl;
    
    // 3. 下载文件
    std::cout << "3. 下载文件:" << std::endl;
    [&]{std::string _c=std::string("curl -s -o \"")+std::string("output/network_test_download.txt")+std::string("\" \"")+std::string(url)+std::string("\" 2>&1");return system(_c.c_str());}();
    std::cout << "下载完成" << std::endl;
    
    // 4. 解析 JSON
    std::cout << "4. 解析 JSON:" << std::endl;
    auto data = html;
    std::cout << data << std::endl;
    std::cout << "" << std::endl;
    
    // 5. 构建 URL
    std::cout << "5. 构建 URL:" << std::endl;
    auto new_url = std::string(base + "/get")+"?"+std::string("name=xu&lang=zh");
    std::cout << new_url << std::endl;
    auto html2 = [&]{std::string _r;char _b[4096];std::string _c=std::string("curl -s \"")+std::string(new_url)+std::string("\" 2>&1");FILE* _f=popen(_c.c_str(),"r");if(_f){while(fgets(_b,sizeof(_b),_f))_r+=_b;pclose(_f);}return _r;}();
    std::cout << html2 << std::endl;
    
    std::cout << "=== 测试完成 ===" << std::endl;
    
    return 0;
}
