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
    auto a = abs(-5);
    std::cout << a << std::endl;
    
    auto b = sqrt(9);
    std::cout << b << std::endl;
    
    auto c = max(10, 20);
    std::cout << c << std::endl;
    
    auto d = min(10, 20);
    std::cout << d << std::endl;
    
    auto e = pow(2, 3);
    std::cout << e << std::endl;
    
    auto f = floor(3.7);
    std::cout << f << std::endl;
    
    auto g = ceil(3.2);
    std::cout << g << std::endl;
    
    auto h = round(3.5);
    std::cout << h << std::endl;
    
    auto i = fmod(10, 3);
    std::cout << i << std::endl;
    
    return 0;
}
