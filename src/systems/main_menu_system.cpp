#include "main_menu_system.hpp"
#include <tasy_engine.hpp>
#include "../components/game_components.hpp"
#include "../game_manager.hpp"

void sky::main_menu_system::update()
{
	auto& eng = tasy::engine::get_engine();
	int buts;
	//Check start game button
	buts = 0;
	for (auto [ent, tag, but] : eng.iter_leading<ui_menu_start_button, tasy::button>()) {
		if ((but.state & tasy::button::Clicked) != 0) {
			state_game_loop::set_level(state_game_loop::level::ellipsoid);
			game_manager::get_game_manager().queue_state(state::GAME);
		}
		++buts;
	}
	assert(buts == 1 && "expected 1 menu start button but either 0 or more were found");

	buts = 0;
	for (auto [ent, tag, but] : eng.iter_leading<ui_menu_exit_button, tasy::button>()) {
		if ((but.state & tasy::button::Clicked) != 0) {
			eng.demand_exit();
		}
		++buts;
	}
	assert(buts == 1 && "expected 1 menu start button but either 0 or more were found");
}
