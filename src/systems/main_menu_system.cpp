#include "main_menu_system.hpp"
#include <tasy_engine.hpp>
#include "../components/game_components.hpp"
#include "../game_manager.hpp"
#include "../leak_detection.hpp"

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
	assert(buts == 2 && "expected 1 menu start button but either 0 or more were found");
}
