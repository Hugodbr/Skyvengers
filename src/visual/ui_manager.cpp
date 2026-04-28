#include "ui_manager.hpp"
#include <tasy_game_api.hpp>
namespace sky {
	ui_manager::ui_manager()
		: text_panel(engine.add_new_panel(true))
	{
		tasy::debugbreak_fail_message("Unimplemented: This ought to be a .lua");
		/*
		tasy::uitext plantilla{};
		plantilla.char_size = 32;
		plantilla.text = "Default Text";
		plantilla.text_colour = tasy::vec4_f32{ 1,0,0,1 };
		plantilla.font_path = "assets/font/PS2P.ttf";
		plantilla.visible = true;
		for (int i = 0; i < ui_text::UI_ELEMS_COUNT; ++i) {
			text_ents[i] = engine.create_entity();
			engine.add_component<tasy::uitext>(text_ents[i], text_panel, plantilla, tasy::vec2_f32{ 0,0 }, tasy::vec2_f32{ 0.2f,0.2f }, true, false);
		}
		initialize_laps();
		initialize_ranking();
		initialize_time();
		*/
	}

	ui_manager::~ui_manager()
	{
		//for (int i = 0; i < UI_ELEMS_COUNT; ++i) {
		//	engine.erase_entity(text_ents[i]);
		//}
	}

	void ui_manager::set_lap(int lap_number, int max_lap)
	{
		(void)lap_number; (void)max_lap;
		/*if (lap_number > max_lap) {
			tasy::log("WARNING: max_lap was greater than lap_number in call to ui_manager::set_lap");
		}
		engine.find_component<tasy::uitext>(tasy::ecs::UITEXT_CMP_ID, text_ents[ui_text::UI_LAPS]).text = std::to_string(lap_number) + "/" + std::to_string(max_lap);*/
		tasy::debugbreak_fail_message("Unimplemented");
	}

	void ui_manager::set_time(int seconds_since_start)
	{
		(void)seconds_since_start;
		/*if (seconds_since_start < 0) {
			tasy::log("WARNING: seconds_since_start was less than 0 on call to ui_manager::set_time");
		}
		engine.find_component<tasy::uitext>(tasy::ecs::UITEXT_CMP_ID, text_ents[ui_text::UI_TIME]).text = std::to_string(seconds_since_start) + " s";*/
		tasy::debugbreak_fail_message("Unimplemented");
	}

	void ui_manager::set_ranking(int ranking)
	{
		(void)ranking;
		/*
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
		engine.find_component<tasy::uitext>(tasy::ecs::UITEXT_CMP_ID, text_ents[ui_text::UI_RANKING]).text = text;*/
		tasy::debugbreak_fail_message("Unimplemented");
	}

	void ui_manager::initialize_laps()
	{
		//auto& rect = engine.find_component<tasy::rect>(tasy::ecs::RECT_CMP_ID, text_ents[ui_text::UI_LAPS]);
		//rect.position = tasy::vec2_f32{ 0.05f,0.05f };
		tasy::debugbreak_fail_message("Unimplemented");
	}

	void ui_manager::initialize_ranking()
	{
		//auto& rect = engine.find_component<tasy::rect>(tasy::ecs::RECT_CMP_ID, text_ents[ui_text::UI_RANKING]);
		//rect.position = tasy::vec2_f32{ 0.8f,0.05f };
		tasy::debugbreak_fail_message("Unimplemented");
	}

	void ui_manager::initialize_time()
	{
	//	auto& rect = engine.find_component<tasy::rect>(tasy::ecs::RECT_CMP_ID, text_ents[ui_text::UI_TIME]);
	//	rect.center = true;
	//	rect.position = tasy::vec2_f32{ 0.55f,0.15f };
		tasy::debugbreak_fail_message("Unimplemented");
	}
}