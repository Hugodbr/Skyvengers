#include "tasy_sparse_set.hpp"
#include <iostream>
#include <string>

int main(){
    tasy::sparse_set set;
    set.insert<int>(2, 10);
    set.insert<int>(10, 3);
    set.insert<int>(0,2);
    set.erase<int>(2);
    std::string output = "";
    for (int& P : set.iter<int>()) {
        output += std::to_string(P) + ", ";
    }
    set.clear<int>();
    std::cout << output << std::endl;
}