#include "tasy_sparse_set.hpp"
#include <iostream>
int main(){
    tasy::sparse_set set;
    for (int& P : set.iter<int>()) {
        std::cout << P << ", ";
    }
}