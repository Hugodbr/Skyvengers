#ifndef STATE_GAME_LOOP
#define STATE_GAME_LOOP

#include "game_state.hpp"

class state_game_loop : public game_state {
public:
	void init() override;
	void update() override;
	void fixed_update() override;
	void exit() override;
	void set_enabled(bool enabled) override;
};

#endif