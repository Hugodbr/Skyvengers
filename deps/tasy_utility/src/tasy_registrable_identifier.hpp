#ifndef TASY_REGISTRABLE_IDENTIFIER_HPP
#define TASY_REGISTRABLE_IDENTIFIER_HPP

#include "tasy_identifier.hpp"

namespace tasy {
    template <typename I>
    struct registrable_identifier_traits : public identifier_traits<I> {
        using base_traits = identifier_traits<I>;
        using offset_unresgistered_type = std::integral_constant<
            typename base_traits::value_type,
            base_traits::value_type_bits::value - base_traits::bits_invalid_type::value - 1ull
        >;
        using bits_unregistered_type = std::integral_constant<typename base_traits::value_type, 1ull>;
        using mask_unregistered_type = typename base_traits::template make_mask<offset_unresgistered_type, bits_unregistered_type>;

        using bits_meta_type = std::conditional_t<
            base_traits::bits_meta_type::value >= 1ull,
            std::integral_constant<typename base_traits::value_type, base_traits::bits_meta_type::value - 1ull>,
            std::integral_constant<typename base_traits::value_type, 0ull>
        >;
    };

    // XXX: the mechanism of extending the identifier bit flags and semantics
    // could be better done more extensible by providing the traits as variadic template arguments to a single indetifier struct.
    // But for the moment this solution suits us.
    // template <typename I>
    // struct registrable_identifier : public identifier<I> {
    //     using base = identifier<I>;
    //     using traits = registrable_identifier_traits<typename base::value_type>;

    //     constexpr bool is_unregistered() const;
    //     constexpr void set_unregistered();
    //     constexpr void unset_unregistered();
    //     constexpr void toggle_unregistered();
    // };

    // template <typename I>
    // inline constexpr bool registrable_identifier<I>::is_unregistered() const {
    //     return (base::value & traits::mask_unregistered_type::value) == traits::mask_unregistered_type::value; 
    // }
    // template <typename I>
    // inline constexpr void registrable_identifier<I>::set_unregistered() {
    //     base::value |= (traits::mask_unregistered_type::value);
    // }
    // template <typename I>
    // inline constexpr void registrable_identifier<I>::unset_unregistered() {
    //     base::value &= ~(traits::mask_unregistered_type::value);
    // }
    // template <typename I>
    // inline constexpr void registrable_identifier<I>::toggle_unregistered() {
    //     base::value ^= (traits::mask_unregistered_type::value);
    // }
}

#endif
