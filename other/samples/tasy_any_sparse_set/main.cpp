#include <tasy_any_sparse_set.hpp>
#include <iostream>
#include <string>

int main(){
    tasy::any_sparse_set set;
    set.insert<int>(2, 10);
    set.insert<int>(10, 3);
    set.emplace<int>(0,2);
    set.insert_or_assign<int>(1,10);
    std::string output = "";
    set.operator[]<int>(5) = 5;
    for (int& P : set.iter<int>()) {
        output += std::to_string(P) + ", ";
    }
    tasy::any_sparse_set::view<int>::iterator ss = set.find<int>(5);
    output += std::to_string(set.getKey<int>(ss)) + ", ";
    set.clear<int>();

    std::cout << output << std::endl;
}