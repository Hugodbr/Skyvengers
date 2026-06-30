#include "level_selection.hpp"
#include "state_game_loop.hpp"
#include "../game_manager.hpp"
#include <tasy_game_api.hpp>

bool sky::state_level_selection::init()
{
	auto& eng = tasy::engine::get_engine();

	const std::string level_name = "assets/ui/selection_level.lua";
	if (!eng.load_level_n_unload_prior_ok(level_name)) {
		tasy::log("Level "+ level_name+ " Could not be loaded. Game will not continue.");
		eng.demand_exit();
		return false;
	}
	return true;
}

void sky::state_level_selection::update(float delta_time)
{
	(void)delta_time;
	auto& engine = tasy::engine::get_engine();
	auto& gm = sky::game_manager::get_game_manager();
	//First button is level 1, second button is level 2, 3rd button is go back
	//Check for each level button & Check for back button
	int i = 0;
	for (auto [ent, button] : engine.iter_leading<tasy::button>()) {
		if (tasy::is_button_clicked(button)) {
			switch (i) {
			case 0:
				state_game_loop::set_level(state_game_loop::ellipsoid);
				gm.queue_state(sky::state::GAME);
				break;
			case 1:
				state_game_loop::set_level(state_game_loop::complex);
				gm.queue_state(sky::state::GAME);
				break;
			case 2:
				gm.queue_state(sky::state::MENU);
				break;
			}
		}
		++i;
	}
	if (i != 3) {
		tasy::log("In level selection there should be 3 buttons, but a different number was found");
		tasy::engine::get_engine().demand_exit();
	}
}
