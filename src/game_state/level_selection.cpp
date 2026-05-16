#include "level_selection.hpp"
#include "state_game_loop.hpp"
#include "../game_manager.hpp"
#include "../leak_detection.hpp"

void sky::state_level_selection::init()
{
	auto& eng = tasy::engine::get_engine();
	eng.load_level_n_unload_prior("assets/ui/selection_level.lua");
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
	assert(i == 3 && "In level selection there should be 3 buttons, but a different number was found");
}
