#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
//#include "game_helper.hpp"

namespace game {
	struct tag_player { };
	extern "C" {
		__declspec(dllexport) void init_game(tasy::engine* engine) {
			tasy::log("Hello world!");
			//engine->create_and_push_scene();
			
			const auto e1 = engine->create_entity();
			const auto e2 = engine->create_entity();
			const auto e3 = engine->create_entity();
			static const auto cmp_tag_player = engine->register_component();

			engine->add_component(cmp_tag_player, e1, tag_player{});
			engine->add_component(cmp_tag_player, e2, tag_player{});
			engine->add_component(cmp_tag_player, e3, tag_player{});


			//std::cout << "Iterating over tag_player components:" << std::endl;
			for (const auto& [player, tag] : engine->iter<tag_player>(cmp_tag_player)) {
				std::cout << "\tPlayer entity: " << player << std::endl;
				//std::cout << '\t' << static_cast<const void*>(&tag) << std::endl;
			}
			

			//UI
			auto pan = engine->add_new_panel(true);
			auto snopi = engine->create_entity();
			engine->add_component<tasy::image2d>(snopi, pan, "assets/img/SNOPI.jpg", tasy::vec2_f32{ 0,0 }, tasy::vec2_f32{1.0f,1.0f}, true);
			
			auto light = engine->create_entity_with_transform();
			engine->add_component<tasy::light>(light);// , tasy::light::types::LT_POINT, );
			auto camera = engine->create_entity_with_transform();
			engine->add_component<tasy::camera>(camera);
			engine->set_as_main_camera(camera);
		}
		__declspec(dllexport) void update_game(tasy::engine* engine) {
			(void)engine;
			//tasy::log("Updating game...");
		}
		__declspec(dllexport) void end_game(tasy::engine* engine) {
			(void)engine;
			tasy::log("Goodbye world!");
		}
		__declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
			(void)engine;
			//tasy::log("Fixed updating game...");
		}
	}

}