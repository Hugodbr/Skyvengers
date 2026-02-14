#include <tasy_identifier_allocator.hpp>
#include <tasy_identifier.hpp>

#include <cstddef>
#include <vector>
#include <iostream>

using entity_id = tasy::identifier<std::size_t>;
using entity = entity_id::value_type;

int main(void) {
    tasy::identifier_allocator<entity_id> entity_allocator{};
    
    const entity single = entity_allocator.allocate().raw();
    std::vector<entity> batch{};
    static constexpr std::size_t batch_size{14};
    batch.reserve(batch_size);

    for (std::size_t i{0}; i < batch_size; ++i) {
        batch.push_back(entity_allocator.allocate().raw());
    }
    const entity last = entity_allocator.allocate().raw();

    std::cout << "Entity (Single): " << single << "\n";
    for (const entity &e : batch) {
        std::cout << "Entity (Batch): " << e << "\n";
    }
    std::cout << "Entity (Last): " << last << "\n";
    
    

    return 0;
}