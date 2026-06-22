#ifndef STATE_RESULTS
#define STATE_RESULTS

#include <array>

#include "game_state.hpp"
#include "../components/constants.hpp"

namespace sky {
	class state_results : public game_state {
	public:
<<<<<<< HEAD
		void init() override;
=======
		static void set_podium(std::array<std::string, sky::PLAYER_COUNT>&& _p_names_in_podium_order);
		static void set_time(long long seconds_since_start);
		bool init() override;
>>>>>>> main
		void update(float delta_time) override;
		void fixed_update(float fixed_delta_time) override;
		void exit() override;

		/// <summary>
		/// Sets order for ranking
		/// </summary>
		static void set_podium(std::array<std::string, sky::PLAYER_COUNT>&& _p_names_in_podium_order);

		/// <summary>
		/// Sets time for the racers
		/// </summary>
		static void set_time(long long seconds_since_start);

	private:

		inline static std::array<std::string, sky::PLAYER_COUNT> player_names_in_podium_order;
		inline static long long seconds_since_start;
	};
}

#endif