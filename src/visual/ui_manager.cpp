#include "ui_manager.hpp"

#include <tasy_game_api.hpp>
#include "../components/game_components.hpp"
#include "../components/constants.hpp"

namespace sky {

	ui_manager::~ui_manager()
	{
		if (entities_were_created) {
			auto& engine = tasy::engine::get_engine();
			for (int i = 0; i < UI_ELEMS_COUNT; ++i) {
				engine.erase_entity(text_ents[i]);
			}
		}
	}

	bool ui_manager::init()
	{
		auto& eng = tasy::engine::get_engine();

		entities_were_created = false;
		if (!eng.instantiate_ok("assets/ui/laps.lua") || !eng.instantiate_ok("assets/ui/ranking.lua") || !eng.instantiate_ok("assets/ui/time.lua")) {
			tasy::log("A prefab from ui_manager could not be loaded succesfully. The game will close now");
			eng.demand_exit();
			return false;
		}

		bool only_one = true;
		for (auto [ent, ui_time_tag] : eng.iter<ui_time_tag>()) {
			text_ents[UI_TIME] = ent;
			if (!only_one)tasy::debugbreak_fail_message("There was more than one entity with ui_time_tag");
			only_one = false;
		}

		only_one = true;
		for (auto [ent, ui_laps_tag] : eng.iter<ui_laps_tag>()) {
			text_ents[UI_LAPS] = ent;
			if (!only_one)tasy::debugbreak_fail_message("There was more than one entity with ui_time_tag");
			only_one = false;
		}

		only_one = true;
		for (auto [ent, ui_ranking_tag] : eng.iter<ui_ranking_tag>()) {
			text_ents[UI_RANKING] = ent;
			if (!only_one)tasy::debugbreak_fail_message("There was more than one entity with ui_time_tag");
			only_one = false;
		}
		entities_were_created = true;
		return true;
	}

	void ui_manager::set_lap(int lap_number, int max_lap)
	{
		if (lap_number > max_lap) {
			tasy::log("WARNING: lap_number was greater than max_lap in call to ui_manager::set_lap");
		}
		tasy::engine::get_engine().find_component<tasy::uitext>(text_ents[ui_text::UI_LAPS]).text = std::to_string(lap_number) + "/" + std::to_string(max_lap);
	}

	void ui_manager::set_time(double seconds_since_start)
	{
		if (seconds_since_start < 0) {
			tasy::log("WARNING: seconds_since_start was less than 0 on call to ui_manager::set_time");
		}
		tasy::engine::get_engine().find_component<tasy::uitext>(text_ents[ui_text::UI_TIME]).text = sky::get_number_with_n_decimals(seconds_since_start, 2) + " s";
	}

	void ui_manager::set_ranking(int ranking)
	{
		if (ranking <= 0) {
			tasy::log("WARNING: ranking was less than 0 on call to ui_manager::set_ranking");
		}
		std::string text = std::to_string(ranking);
		switch (ranking) {
		case 1: text += "st"; break;
		case 2: text += "nd"; break;
		case 3: text += "rd"; break;
		default: text += "th"; break;
		}
		tasy::engine::get_engine().find_component<tasy::uitext>(text_ents[ui_text::UI_RANKING]).text = text;
	}
}