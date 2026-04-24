#ifndef STATE_PAUSE
#define STATE_PAUSE

#include "game_state.hpp"
namespace sky {
	class state_pause : public game_state {
	public:
		void init() override;
		void update() override;
		void fixed_update() override;
		void exit() override;
		void set_enabled(bool enabled) override;
	};
}

#endif