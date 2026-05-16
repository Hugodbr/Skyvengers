#include "state_results.hpp"

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
#include "../systems/main_menu_system.hpp"
#include "../components/game_components.hpp"


#include "../game_manager.hpp"
#include "../leak_detection.hpp"
namespace sky {
	void state_results::init()
	{
		tasy::log("RESULTS_MENU");
		auto &eng = tasy::engine::get_engine();

		eng.load_level_n_unload_prior("assets/ui/results_ui_menu.lua");

		//DO THIS BEFORE CALLING THIS FUNCTION:
		//set_podium(std::array<std::string, sky::PLAYER_COUNT>{
		//	"a", "b", "c", "d", "e", "f", "g", "h"
		//});
		//END DO THIS

		//Hacer que cuadre el texto de cada botón con las posiciones finales
		int i = 0;
		for (auto [ent, txt] : eng.iter_leading<tasy::uitext&>()) {
			txt.text = player_names_in_podium_order[i];
			++i;
			if (i >= sky::PLAYER_COUNT) break;
		}

		int idx = 0;
		for (auto [ent, tag, txt] : eng.iter_leading<sky::ui_time_tag, tasy::uitext&>()) {
			txt.text = tasy::format_as_clock_min_sec_mill(seconds_since_start);
			++idx;
		}
		assert(idx == 1 && "None or More than one time counter were found on this scene. There should be exactly 1");
		(void)idx;
	}

	void state_results::update(float delta_time)
	{
		(void)delta_time;
		sky::main_menu_system::update();
	}

	void state_results::fixed_update(float fixed_delta_time)
	{
		(void)fixed_delta_time;
	}

	void state_results::exit()
	{
		//manager.queue_exit_state(game::CURRENT_STATE);
	}
	void state_results::set_podium(std::array<std::string, sky::PLAYER_COUNT>&& _p_names_in_podium_order) {
		player_names_in_podium_order = _p_names_in_podium_order;
	}
	void state_results::set_time(long long _seconds_since_start)
	{
		seconds_since_start = _seconds_since_start;	
	}
}