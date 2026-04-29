#ifndef STATE_PAUSE
#define STATE_PAUSE

#include "game_state.hpp"
namespace sky {
	class state_pause : public game_state {
	public:
		void init() override;
		void update(float delta_time) override;
		void fixed_update(float fixed_delta_time) override;
		void exit() override;
		void set_enabled(bool enabled) override;
	};
}

#endif