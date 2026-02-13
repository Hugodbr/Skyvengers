#ifndef TASY_IDENTIFIER_HPP
#define TASY_IDENTIFIER_HPP

#include <type_traits>
#include <cstddef>
#include <cassert>
#include <cstdlib>

namespace tasy {
    template <typename I>
    struct identifier {
        using type = I;
        using type_size = std::integral_constant<std::size_t, sizeof(type)>;
        using type_bits = std::integral_constant<std::size_t, type_size::value << 3ull>;
        
        using offset_index_type = std::integral_constant<type, 0ull>;
        using bits_index_type = std::integral_constant<
            type,
            type_bits::value - (type_bits::value >> 2ull)
        >;
        using mask_index_type = std::integral_constant<
            type,
            ((1ull << bits_index_type::value) - 1ull) << offset_index_type::value
        >;

        using offset_meta_type = std::integral_constant<
            type,
            offset_index_type::value + bits_index_type::value
        >;
        using bits_meta_type = std::integral_constant<type, type_bits::value - offset_meta_type::value>;
        using mask_meta_type = std::integral_constant<
            type,
            ((1ull << bits_meta_type::value) - 1ull) << offset_meta_type::value
        >;


        type value{};

        constexpr type read_index() const;
        constexpr void write_index(const type index);

        constexpr bool is_invalid() const;
        constexpr void set_invalid();
        constexpr void unset_invalid();
        constexpr void toggle_invalid();

        constexpr bool is_max() const;
    };
    
    template <typename I>
    inline constexpr identifier<I>::type identifier<I>::read_index() const {
        return (value & mask_index_type::value) >> offset_index_type::value;
    }
    template <typename I>
    inline constexpr void identifier<I>::write_index(const type index) {
        value =
            (value & ~mask_index_type::value)
            | ((index << offset_index_type::value) & mask_index_type::value);
    }

    template <typename I>
    inline constexpr bool identifier<I>::is_invalid() const {
        return (value & (1ull << (type_bits::value - 1ull))) != identifier<I>::type{0ull};
    }
    template <typename I>
    inline constexpr void identifier<I>::set_invalid() {
        value |= (1ull << (type_bits::value - 1ull));
    }
    template <typename I>
    inline constexpr void identifier<I>::unset_invalid() {
        value &= ~(1ull << (type_bits::value - 1ull));
    }
    template <typename I>
    inline constexpr void identifier<I>::toggle_invalid() {
        value ^= (1ull << (type_bits::value - 1ull));
    }

    template <typename I>
    inline constexpr bool identifier<I>::is_max() const {
        return (value & mask_index_type::value) == mask_index_type::value;
    }

    
    template <typename I>
    constexpr identifier<I> make_identifier_from_unchecked(const I id);
    template <typename I>
    constexpr identifier<I> make_identifier_from_valid(const I id);
    template <typename I>
    constexpr identifier<I> make_identifier_from_invalid(const I id);

    template <typename I>
    constexpr identifier<I> make_identifier_from_unchecked(const I id) {
        return identifier<I>{id};
    }
    template <typename I>
    constexpr identifier<I> make_identifier_from_valid(const I id) {
        const identifier<I> result{id};
        if (result.is_invalid()) {
            assert(false && "error: called make_identifier_from_valid<I>() with an invalid id");
            std::exit(EXIT_FAILURE);
        }
        return result;
    }
    template <typename I>
    constexpr identifier<I> make_identifier_from_invalid(const I id) {
        const identifier<I> result{id};
        if (!result.is_invalid()) {
            assert(false && "error: called make_identifier_from_invalid<I>() with a valid id");
            std::exit(EXIT_FAILURE);
        }
        return result;
    }

    using entity = identifier<uint64_t>;
    
}

#endif
