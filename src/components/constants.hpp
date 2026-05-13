#pragma once

namespace sky{
    constexpr int PLAYER_COUNT = 5;

    inline std::string get_number_with_n_decimals(double number, int n) {
        return std::to_string(number).substr(0, std::to_string(number).find(".") + n + 1);
    }
}