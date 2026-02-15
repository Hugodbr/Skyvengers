#ifndef TASY_IDENTIFIER_HPP
#define TASY_IDENTIFIER_HPP

#include <type_traits>
#include <cstddef>
#include <cassert>
#include <cstdlib>

namespace tasy {

    template <typename I>
    struct identifier_traits {
        using value_type = I;
        using value_type_size = std::integral_constant<std::size_t, sizeof(value_type)>;
        using value_type_bits = std::integral_constant<std::size_t, value_type_size::value << 3ull>;
        
        template <typename Offset, typename Bits>
        using make_mask = std::integral_constant<
            value_type,
            ((1ull << Bits::value) - 1ull) << Offset::value
        >;

        using offset_index_type = std::integral_constant<value_type, 0ull>;
        using bits_index_type = std::integral_constant<
            value_type,
            value_type_bits::value - (value_type_bits::value >> 2ull)
        >;
        using mask_index_type = make_mask<offset_index_type, bits_index_type>;

        using offset_invalid_type = std::integral_constant<value_type, value_type_bits::value - 1ull>;
        using bits_invalid_type = std::integral_constant<value_type, 1ull>;
        using mask_invalid_type = make_mask<offset_invalid_type, bits_invalid_type>;

        using offset_meta_type = std::integral_constant<
            value_type,
            offset_index_type::value + bits_index_type::value
        >;
        using bits_meta_type = std::conditional_t<
            offset_invalid_type::value >= offset_meta_type::value,
            std::integral_constant<value_type, offset_invalid_type::value - offset_meta_type::value>,
            std::integral_constant<value_type, 0ull>
        >;
        using mask_meta_type = make_mask<offset_meta_type, bits_meta_type>;
    };

    template <typename I>
    struct identifier {
        using traits = identifier_traits<I>;
        using value_type = traits::value_type;
        
        value_type value{};

        constexpr value_type raw() const;
        constexpr value_type &raw();

        constexpr value_type read_index() const;
        constexpr void write_index(const value_type index);

        constexpr bool is_invalid() const;
        constexpr void set_invalid();
        constexpr void unset_invalid();
        constexpr void toggle_invalid();

        // constexpr bool is_max() const;
    };

    template <typename I>
    inline constexpr identifier<I>::value_type identifier<I>::raw() const {
        return value;
    }
    template <typename I>
    inline constexpr identifier<I>::value_type &identifier<I>::raw() {
        return value;
    }

    template <typename I>
    inline constexpr identifier<I>::value_type identifier<I>::read_index() const
    {
        return (value & traits::mask_index_type::value) >> traits::offset_index_type::value;
    }
    template <typename I>
    inline constexpr void identifier<I>::write_index(const value_type index) {
        value =
            (value & ~traits::mask_index_type::value)
            | ((index << traits::offset_index_type::value) & traits::mask_index_type::value);
    }

    template <typename I>
    inline constexpr bool identifier<I>::is_invalid() const {
        return (value & traits::mask_invalid_type::value) == traits::mask_invalid_type::value;
    }
    template <typename I>
    inline constexpr void identifier<I>::set_invalid() {
        value |= (traits::mask_invalid_type::value);
    }
    template <typename I>
    inline constexpr void identifier<I>::unset_invalid() {
        value &= ~(traits::mask_invalid_type::value);
    }
    template <typename I>
    inline constexpr void identifier<I>::toggle_invalid() {
        value ^= (traits::mask_invalid_type::value);
    }

    // template <typename I>
    // inline constexpr bool identifier<I>::is_max() const {
    //     return (value & mask_index_type::value) == mask_index_type::value;
    // }

    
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
}

#endif
