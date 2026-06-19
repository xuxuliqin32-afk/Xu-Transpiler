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
    std::string s = "Hello, World!";
    
    auto a = s.length();
    std::cout << a << std::endl;
    
    auto b = s.find("World");
    std::cout << b << std::endl;
    
    auto c = s.substr(0, 5);
    std::cout << c << std::endl;
    
    auto d = [&]{std::string _s=s;size_t _i;while((_i=_s.find("Hello"))!=std::string::npos){_s.replace(_i,std::string("Hello").size(),"Hi");}return _s;}();
    std::cout << d << std::endl;
    
    auto e = [&]{std::string _s=s;std::string _d=",";std::vector<std::string> _r;size_t _p=0,_f;while((_f=_s.find(_d,_p))!=std::string::npos){_r.push_back(_s.substr(_p,_f-_p));_p=_f+_d.size();}_r.push_back(_s.substr(_p));return _r;}();
    std::cout << e << std::endl;
    
    auto f = [&]{std::string _r=s;std::transform(_r.begin(),_r.end(),_r.begin(),::toupper);return _r;}();
    std::cout << f << std::endl;
    
    auto g = [&]{std::string _r=s;std::transform(_r.begin(),_r.end(),_r.begin(),::tolower);return _r;}();
    std::cout << g << std::endl;
    
    auto h = [&]{std::string _r="  Hello  ";size_t _a=_r.find_first_not_of(" \t\n\r");size_t _b=_r.find_last_not_of(" \t\n\r");return(_a==std::string::npos)?"":_r.substr(_a,_b-_a+1);}();
    std::cout << h << std::endl;
    
    auto i = std::string(s).find("World") != std::string::npos;
    std::cout << i << std::endl;
    
    auto j = s.rfind("Hello", 0) == 0;
    std::cout << j << std::endl;
    
    auto k = s.size() >= std::string("!").size() && s.rfind("!") == s.size() - std::string("!").size();
    std::cout << k << std::endl;
    
    auto l = [&]{std::string _r;for(int _i=0;_i<3;++_i)_r+="Hi";return _r;}();
    std::cout << l << std::endl;
    
    return 0;
}
