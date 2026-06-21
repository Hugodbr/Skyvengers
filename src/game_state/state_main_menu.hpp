#ifndef STATE_MAIN_MENU
#define STATE_MAIN_MENU

#include "game_state.hpp"

namespace sky {

	class state_main_menu : public game_state {

	public:
		void init() override;
		void update(float delta_time) override;
		void fixed_update(float fixed_delta_time) override;
		void exit() override;

		/// <summary>
		/// Activates or deactivates state
		/// </summary>
		void set_enabled(bool enabled);
	};
}

#endif