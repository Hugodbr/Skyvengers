#ifndef TASY_IDENTIFIER_ALLOCATOR_HPP
#define TASY_IDENTIFIER_ALLOCATOR_HPP

#include <vector>

namespace tasy {
    template <typename Identifier>
    struct identifier_allocator {
        using identifier_type = Identifier;
        std::vector<identifier_type> identifiers{};
        std::size_t free_count{};
        std::size_t free_next{};
        
        // TODO: [...]
    };
} 

#endif
