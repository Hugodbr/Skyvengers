#ifndef TASY_STORAGE_HPP
#define TASY_STORAGE_HPP

#include <cstdint>
// #include <shared_mutex>
#include <tasy_any_sparse_set.hpp>

namespace tasy {
    struct storage {
        using flags_underlying_type = std::uint8_t;
        enum flags : flags_underlying_type {
            flags_none = 0ull,
            flags_dirty = 1ull << 0ull,
            // XXX: potential flags
            // flags_readonly = 1ull << 1ull,
            // flags_has_side_effects = 1ull << 2ull,
            // flags_engine_storage = 1ull << 3ull,
        };
        
        // void *userdata{nullptr}; // XXX
        // std::shared_mutex mutex{}; // XXX: this works as a read/write lock for the storage.
        any_sparse_set components{};
        flags_underlying_type flags{flags::flags_none};

        // TODO: methods
    };
}

#endif