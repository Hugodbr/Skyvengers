#include "tasy_sparse_set.hpp"
#include <iostream>
#include <string>
int main(){
    tasy::sparse_set set;
    set.insert<int>(2, 10);
    set.insert<int>(10, 3);
    set.emplace<int>(0,2);
    set.insert_or_assign<int>(1,10);
    std::string output = "";
    set.operator[]<int>(5) = 5;
    for (int& P : set.iter<int>()) {
        output += std::to_string(P) + ", ";
    }
    output += std::to_string(set.contains<int>(6)) + ", ";
    set.clear<int>();
}