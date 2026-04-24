#ifndef STATE_RESULTS
#define STATE_RESULTS

#include "game_state.hpp"
namespace sky {
	class state_results : public game_state {
	public:
		void init() override;
		void update() override;
		void fixed_update() override;
		void exit() override;
		void set_enabled(bool enabled) override;
	};
}

#endif