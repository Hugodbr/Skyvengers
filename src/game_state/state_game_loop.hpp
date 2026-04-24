#pragma once
#include "game_state.hpp"
namespace sky {
	class state_game_loop : public game_state {
	public:
		void init() override;
		void enter() override;
		void update() override;
		void fixed_update() override;
		void exit() override;
		void set_enabled(bool enabled) override;
	};
}


