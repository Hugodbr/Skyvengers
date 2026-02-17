#pragma once

#include <cstddef>
#include <tasy_identifier.hpp>
namespace tasy{
    using node_id_t = identifier<identifier_traits<std::size_t>>;
    using scene_id_t = identifier<identifier_traits<std::size_t>>;

    using node = node_id_t::value_type;
    using scene = scene_id_t::value_type;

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
}