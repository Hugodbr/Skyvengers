#pragma once

#include <cstddef>
#include <tasy_identifier.hpp>
namespace tasy{
    using node_id_t = identifier<identifier_traits<std::size_t>>;
    using scene_id_t = identifier<identifier_traits<std::size_t>>;

    using node = node_id_t::value_type;
    using scene = scene_id_t::value_type;
}