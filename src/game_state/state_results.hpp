#ifndef STATE_RESULTS
#define STATE_RESULTS

#include "game_state.hpp"
#include "../components/constants.hpp"
#include <array>

namespace sky {
	class state_results : public game_state {
	private:
		inline static std::array<std::string, sky::PLAYER_COUNT> player_names_in_podium_order;
		inline static long long seconds_since_start;
	public:
		static void set_podium(std::array<std::string, sky::PLAYER_COUNT>&& _p_names_in_podium_order);
		static void set_time(long long seconds_since_start);
		void init() override;
		void update(float delta_time) override;
		void fixed_update(float fixed_delta_time) override;
		void exit() override;
	};
}

#endif