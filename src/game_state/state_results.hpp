#ifndef STATE_RESULTS
#define STATE_RESULTS

#include "game_state.hpp"

namespace sky {
class state_results : public game_state {
public:
	void init() override;
	void update(float delta_time) override;
	void fixed_update(float fixed_delta_time) override;
	void exit() override;
};
}

#endif