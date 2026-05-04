#include "state_results.hpp"

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
#include "../systems/main_menu_system.hpp"


#include "../game_manager.hpp"
namespace sky {
	void state_results::init()
	{
		tasy::log("RESULTS_MENU");
		auto &eng = tasy::engine::get_engine();

		eng.load_level("assets/ui/results_ui_menu.lua");

		//FIXME
		//// Camara
		//tasy::entity cam_ent = ecstasy.create_entity_with_transform();
		//ecstasy.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, cam_ent).pos = tasy::vec3_f32{ 0.0f, 20.0f, 30.0f };
		//ecstasy.add_component<tasy::camera>(cam_ent);
		//ecstasy.set_as_main_camera(cam_ent);

		//// UI Menu
		//back_panel = ecstasy.add_new_panel(true);
		//button_panel = ecstasy.add_new_panel(true);
		//stats_panel = ecstasy.add_new_panel(false);

		//tasy::entity bg_ent = ecstasy.create_entity();
		//ecstasy.add_component(get_cmp_id(MENU_TAG), bg_ent, menu_tag{});
		//ecstasy.add_component<tasy::image2d>(bg_ent, back_panel, "assets/GUI/menu/Background.png", tasy::vec2_f32{ 0.5f, 0.5f }, tasy::vec2_f32{ 1.0f, 1.0f }, true, true);

		//// UI Buttons
		//const tasy::vec2_f32 btn_size = { 0.3f, 0.08f };
		//const float center_x = 0.5f;

		//struct ButtonData {
		//	tasy::entity* out_ent;
		//	std::string base_name;
		//	float y_pos;
		//};

		//// Usamos los punteros a nuestras variables de la clase (.hpp)
		//ButtonData buttons[] = {
		//	{ &back_button,  "Return",  0.55f },
		//	{ &exit_button,  "Exit", 0.70f }
		//};

		//for (const auto& btn : buttons) {
		//	*btn.out_ent = ecstasy.create_entity();
		//	ecstasy.add_component(get_cmp_id(MENU_TAG), *btn.out_ent, menu_tag{});

		//	std::string normal_img = "assets/GUI/menu/" + btn.base_name + ".png";
		//	std::string hover_img = "assets/GUI/menu/" + btn.base_name + "Hover.png";

		//	ecstasy.add_component<tasy::button>(
		//		*btn.out_ent, button_panel,
		//		normal_img, hover_img, normal_img,
		//		tasy::vec2_f32{ center_x, btn.y_pos }, btn_size, true, true
		//	);
		//}

		//// Stats UI
		//// First
		//create_pos(&first, tasy::vec2_f32{ 0.5f, -0.05f }, tasy::vec2_f32{ 0.5f, 0.2f });

		//// Second
		//create_pos(&second, tasy::vec2_f32{ 0.5f, 0.05f }, tasy::vec2_f32{ 0.3f, 0.15f });

		//// Third
		//create_pos(&third, tasy::vec2_f32{ 0.5f, 0.15f }, tasy::vec2_f32{ 0.3f, 0.15f });

		//// Third
		//create_pos(&fourth, tasy::vec2_f32{ 0.5f, 0.25f }, tasy::vec2_f32{ 0.3f, 0.15f });

		//// Third
		//create_pos(&fifth, tasy::vec2_f32{ 0.5f, 0.35f }, tasy::vec2_f32{ 0.3f, 0.15f });

		//// Back to Main Menu Button
		//back_button = ecstasy.create_entity();
		//ecstasy.add_component(get_cmp_id(MENU_TAG), back_button, menu_tag{});
		//ecstasy.add_component<tasy::button>(
		//	back_button, stats_panel,
		//	"assets/GUI/menu/Volver.png", "assets/GUI/menu/VolverHover.png", "assets/GUI/menu/Volver.png",
		//	tasy::vec2_f32{ 0.15f, 0.15f }, tasy::vec2_f32{ 0.2f, 0.08f }, 
		//	true, true
		//);

		//// Exit Game Button
		//exit_button = ecstasy.create_entity();
		//ecstasy.add_component(get_cmp_id(MENU_TAG), exit_button, menu_tag{});
		//ecstasy.add_component<tasy::button>(
		//	exit_button, stats_panel,
		//	"assets/GUI/menu/Exit.png", "assets/GUI/menu/ExitHover.png", "assets/GUI/menu/Exit.png",
		//	tasy::vec2_f32{ 0.15f, 0.1f }, tasy::vec2_f32{ 0.2f, 0.08f }, 
		//	true, true
		//);
	}

	void state_results::update(float delta_time)
	{
		(void)delta_time;
		sky::main_menu_system::update();
		// FIXME
		//// Recorremos todos los botones de la pantalla
		//for (auto [ent, btn, tag] : ecstasy.iter_leading<tasy::button&, menu_tag&>(tasy::ecs::BUTTON_CMP_ID, get_cmp_id(MENU_TAG))) {

		//	// Si el boton actual ha sido pulsado
		//	if ((btn.state & tasy::button::Clicked) != 0) {

		//		// Comparamos la ID actual con las que guardamos
		//		if (ent == back_button) {
		//			tasy::log("Volver al menu principal");
		//			ecstasy.set_panel_visible(stats_panel, false);
		//			ecstasy.set_panel_visible(button_panel, true);
		//		}
		//		else if (ent == exit_button) {
		//			tasy::log("Cerrar juego");
		//			ecstasy.demand_exit();
		//		}
		//	}
		//}
	}

	void state_results::fixed_update(float fixed_delta_time)
	{
		(void)fixed_delta_time;
	}

	void state_results::exit()
	{
		//manager.queue_exit_state(game::CURRENT_STATE);
	}

	void state_results::set_enabled(bool enabled)
	{
		(void)enabled;
	}

	void state_results::create_pos(tasy::entity* entity, tasy::vec2_f32 pos, tasy::vec2_f32 size)
	{
		//entity = ecstasy.create_entity();
		//ecstasy.add_component(get_cmp_id(MENU_TAG), entity, menu_tag{});

		//tasy::uitext text_score_data;
		//text_score_data.text = "AVION ROJO"; //Aqui definimos el nombre con lo del vector de entidades ordenadas
		//text_score_data.font_path = "assets/GUI/fonts/Concert1.ttf";
		//text_score_data.char_size = 0.05f;
		//text_score_data.text_colour = tasy::vec4_f32{ 1.0f, 1.0f, 1.0f, 1.0f }; // Blanco
		//text_score_data.visible = true;

		//ecstasy.add_component<tasy::uitext>(
		//	first, stats_panel, text_score_data,
		//	pos, size,
		//	true, true
		//);
		(void)entity;
		(void)pos;
		(void)size;
	}
}