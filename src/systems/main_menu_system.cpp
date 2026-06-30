#include "main_menu_system.hpp"

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include "../components/game_components.hpp"
#include "../game_manager.hpp"

void sky::main_menu_system::update()
{
	auto& eng = tasy::engine::get_engine();
	int buts;
	//Check start game button
	buts = 0;
	auto& gm = game_manager::get_game_manager();
	for (auto [ent, but] : eng.iter_leading<tasy::button>()) {
		if ((but.state & tasy::button::Clicked) != 0) {
			switch (buts) {
			case 0:
				gm.queue_state(state::LEVEL_SELECTION);
				break;
			case 1:
				eng.demand_exit();
				break;
			}
		}
		++buts;
	}
	if (buts != 2) {
		tasy::log("Expected 2 start menu buttons but either too many or too few were found.");
		tasy::engine::get_engine().demand_exit();
	}
}
