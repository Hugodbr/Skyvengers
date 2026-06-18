#pragma once

#include "game_state.hpp"

namespace sky {
	class state_level_selection : public game_state {
		virtual bool init() override;
		virtual void update(float delta_time) override;
		virtual void fixed_update(float delta_time)override { (void)delta_time; };
	};
}