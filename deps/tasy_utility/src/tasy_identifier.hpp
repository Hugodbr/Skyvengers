#ifndef TASY_IDENTIFIER_HPP
#define TASY_IDENTIFIER_HPP

#include <type_traits>
#include <cstddef>
#include <cassert>
#include <cstdlib>

#include "tasy_type_list.hpp"
#include "tasy_error.hpp"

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

    template <typename ...Traits>
    struct identifier {
        using traits_list = type_list<Traits...>;
        static_assert(!type_list_empty_v<traits_list>, "error: identifier must have at least one trait");
        using traits_main = type_list_front_t<traits_list>;

        static_assert(
            std::conjunction_v<std::is_same<typename traits_main::value_type, typename Traits::value_type>...>,
            "error: all traits must be of type identifier_traits<T>"
        );
        static_assert(
            std::conjunction_v<std::is_same<typename traits_main::mask_index_type, typename Traits::mask_index_type>...>,
            "error: all traits must have the same mask_index_type"
        );

        using value_type = traits_main::value_type;
        value_type value{};

        constexpr value_type raw() const;
        constexpr value_type &raw();

        constexpr value_type read_index() const;
        constexpr void write_index(const value_type index);
        
        constexpr bool is_invalid() const;
        constexpr void set_invalid();
        constexpr void unset_invalid();
        constexpr void toggle_invalid();

        template <typename Trait>
        constexpr bool is_invalid() const;
        template <typename Trait>
        constexpr void set_invalid();
        template <typename Trait>
        constexpr void unset_invalid();
        template <typename Trait>
        constexpr void toggle_invalid();

        template <std::size_t TraitIndex>
        constexpr bool is_invalid() const;
        template <std::size_t TraitIndex>
        constexpr void set_invalid();
        template <std::size_t TraitIndex>
        constexpr void unset_invalid();
        template <std::size_t TraitIndex>
        constexpr void toggle_invalid();

        // constexpr bool is_max() const;
    };

    template <typename ...Traits>
    inline constexpr identifier<Traits...>::value_type identifier<Traits...>::raw() const {
        return value;
    }
    template <typename ...Traits>
    inline constexpr identifier<Traits...>::value_type &identifier<Traits...>::raw() {
        return value;
    }

    template <typename ...Traits>
    inline constexpr identifier<Traits...>::value_type identifier<Traits...>::read_index() const {
        return (value & traits_main::mask_index_type::value) >> traits_main::offset_index_type::value;
    }
    template <typename ...Traits>
    inline constexpr void identifier<Traits...>::write_index(const value_type index) {
        value =
            (value & ~traits_main::mask_index_type::value)
            | ((index << traits_main::offset_index_type::value) & traits_main::mask_index_type::value);
    }

    template <typename ...Traits>
    template <typename Trait>
    inline constexpr bool identifier<Traits...>::is_invalid() const {
        static_assert(type_list_contains_v<traits_list, Trait>, "error: trait is not part of the identifier's traits");
        return (value & Trait::mask_invalid_type::value) == Trait::mask_invalid_type::value;
    }
    template <typename ...Traits>
    template <typename Trait>
    inline constexpr void identifier<Traits...>::set_invalid() {
        static_assert(type_list_contains_v<traits_list, Trait>, "error: trait is not part of the identifier's traits");
        value |= (Trait::mask_invalid_type::value);
    }
    template <typename ...Traits>
    template <typename Trait>
    inline constexpr void identifier<Traits...>::unset_invalid() {
        static_assert(type_list_contains_v<traits_list, Trait>, "error: trait is not part of the identifier's traits");
        value &= ~(Trait::mask_invalid_type::value);
    }
    template <typename ...Traits>
    template <typename Trait>
    inline constexpr void identifier<Traits...>::toggle_invalid() {
        static_assert(type_list_contains_v<traits_list, Trait>, "error: trait is not part of the identifier's traits");
        value ^= (Trait::mask_invalid_type::value);
    }

    template <typename ...Traits>
    template <std::size_t TraitIndex>
    inline constexpr bool identifier<Traits...>::is_invalid() const {
        return is_invalid<type_list_at_t<traits_list, TraitIndex>>();
    }
    template <typename ...Traits>
    template <std::size_t TraitIndex>
    inline constexpr void identifier<Traits...>::set_invalid() {
        set_invalid<type_list_at_t<traits_list, TraitIndex>>();
    }
    template <typename ...Traits>
    template <std::size_t TraitIndex>
    inline constexpr void identifier<Traits...>::unset_invalid() {
        unset_invalid<type_list_at_t<traits_list, TraitIndex>>();
    }
    template <typename ...Traits>
    template <std::size_t TraitIndex>
    inline constexpr void identifier<Traits...>::toggle_invalid() {
        toggle_invalid<type_list_at_t<traits_list, TraitIndex>>();
    }

    
    template <typename ...Traits>
    inline constexpr bool identifier<Traits...>::is_invalid() const {
        return is_invalid<traits_main>();
    }
    template <typename ...Traits>
    inline constexpr void identifier<Traits...>::set_invalid() {
        set_invalid<traits_main>();
    }
    template <typename ...Traits>
    inline constexpr void identifier<Traits...>::unset_invalid() {
        unset_invalid<traits_main>();
    }
    template <typename ...Traits>
    inline constexpr void identifier<Traits...>::toggle_invalid() {
        toggle_invalid<traits_main>();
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
        if (result.is_invalid()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: called make_identifier_from_valid<I>() with an invalid id");
        }
        return result;
    }
    template <typename I>
    constexpr identifier<I> make_identifier_from_invalid(const I id) {
        const identifier<I> result{id};
        if (!result.is_invalid()) tasy_unlikely {
            tasy::debugbreak_fail_message("error: called make_identifier_from_invalid<I>() with a valid id");
        }
        return result;
    }
}

#endif
