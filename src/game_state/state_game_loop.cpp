#include "state_game_loop.hpp"

#include <cassert>

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include "game_manager.hpp"
#include "components/game_components.hpp"


namespace sky {
	void state_game_loop::comunicate_end()
	{
		auto& gm = game_manager::get_game_manager();
		auto& eng = tasy::engine::get_engine();
		std::array<std::string, sky::PLAYER_COUNT> podio{};
		for (auto [ent, aviones, progress] : eng.iter<const sky::plane_tag&, const sky::race_progress&>()) {
			if (ent == gm.player) {
				podio[progress.rank-1] = "Player";
			}
			else {
				podio[progress.rank-1] = "Enemigo" + std::to_string(ent - gm.player);
			}
		}
		state_results::set_podium(std::move(podio));
	}
	void state_game_loop::init()
	{
		tasy::engine& engine = tasy::engine::get_engine();
		try {
			engine.load_level_n_unload_prior(level_name);
		}
		catch (const std::exception& e) {
			tasy::log(std::string("LUA FATAL ERROR: ") + e.what());
		}

		cam_sys = std::make_unique<camera_system>();
		cam_sys->init();

		auto cam_view = engine.iter_leading< tasy::camera, tasy::position&>();
		assert(cam_view.begin() != cam_view.end() && "[state_game_loop::init] NO CAMERA FOUND.");

		auto player_view = engine.iter_leading<sky::player_tag, tasy::position&, tasy::orientation&, tasy::aabb>();
		assert(player_view.begin() != player_view.end() && "[camera_system::update_third_person_camera] NO PLAYER FOUND.");
		auto [player, player_tag, player_pos_cmp, player_ori_cmp, aabb] = *player_view.begin();
		game_manager::get_game_manager().player = player;

		mov_sys = std::make_unique<plane_movement_system>();
		mov_sys->init();
		coll_sys = std::make_unique<collision_system>();
		coll_sys->init();
		lap_sys = std::make_unique<lap_system>();
		lap_sys->init();

		chrono = new tasy::chrono();
		ui_mngr = new ui_manager();

		auto fline_view = engine.iter<finish_line&>();
		assert(fline_view.begin() != fline_view.end() && "[state_game_loop::init] NO FINISH LINE FOUND.");
		
		auto [fline, fl_cmp] = *fline_view.begin();

		ui_mngr->set_lap(fl_cmp.curr_lap, fl_cmp.num_laps);

		//engine.play_sound(player);
		for (auto [ent, plane_tag] : engine.iter_leading<sky::plane_tag>()) {
			engine.play_sound(ent);
		}

		for (auto [ent, speaker_tag] : engine.iter_leading<sky::speaker_tag>()) {
			engine.play_sound(ent);
		}

		if (engine.instantiate_ok("assets/ui/tutorial_image.lua", learn_how_to_play_image)) {
			learn_htp_image_is_active = true;
		}else learn_htp_image_is_active = false;
		//engine.set_physics_enable(false);

		for (auto [ent, the_dancing_sinbad_tag] : engine.iter_leading<sky::dancing_sinbad_tag>()) {
			//engine.get_all_entity_animations(ent);
			engine.play_animation(ent, "Dance");
		}
	}

	void state_game_loop::update(float delta_time)
	{
		//Cosas

		///Para hacer esto hay que hacerlo con un mensaje o algo por el estilo
		//if (ecstasy.get_key_down(tasy::input::Esc)) {
		//	manager.queue_init_state(game::MENU);
		//}
		// tasy::log("GAME_LOOP UPDATE");

		tasy::engine& engine = tasy::engine::get_engine();
		//auto player_view = engine.iter<tasy::position&, tasy::orientation&, sky::player_tag, tasy::aabb>();
		//assert(player_view.begin() != player_view.end() && "[camera_system::update_third_person_camera] NO PLAYER FOUND.");
		//auto [player, player_pos_cmp, player_ori_cmp, player_tag, aabb] = *player_view.begin();
		//engine.play_sound(player);

		engine.audio_update();
		cam_sys->update(delta_time);
		mov_sys->update(delta_time);
		coll_sys->update(delta_time);
		lap_sys->update(delta_time);

		// ui_mngr->set_time(chrono->get_time_seconds());

		auto fline_view = engine.iter<finish_line&>();
		assert(fline_view.begin() != fline_view.end() && "[state_game_loop::init] NO FINISH LINE FOUND.");
		
		auto [fline, fl_cmp] = *fline_view.begin();
		if (fl_cmp.curr_lap > 0) {
			ui_mngr->set_time(chrono->get_time_seconds());
			ui_mngr->set_lap(fl_cmp.curr_lap, fl_cmp.num_laps);
		}
		else {
			ui_mngr->set_time(0.0);
		}

		if (engine.get_key_up(tasy::input::Key::Enter)) {
			game_manager::get_game_manager().queue_state(sky::RESULTS);
		}
	}

	void state_game_loop::fixed_update(float fixed_delta_time)
	{
		if (chrono->get_time_seconds() > time_to_show_tutorial_image && learn_htp_image_is_active) {
			tasy::engine::get_engine().erase_entity(learn_how_to_play_image);
			learn_htp_image_is_active = false;
			//tasy::engine::get_engine().set_physics_enable(true);
		}
		// tasy::log("GAME_LOOP FIXED UPDATE");

		cam_sys->fixed_update(fixed_delta_time);
		mov_sys->fixed_update(fixed_delta_time);
		coll_sys->fixed_update(fixed_delta_time);
		lap_sys->fixed_update(fixed_delta_time);
	}

	void state_game_loop::exit()
	{
		///Por ahora lo dejo asi
		//if(chrono!=nullptr)
		comunicate_end();
		
		state_results::set_time(chrono->get_time_milliseconds());
		

		tasy::engine& engine = tasy::engine::get_engine();
		//engine.play_sound(player);
		for (auto [ent, plane_tag] : engine.iter_leading<sky::plane_tag>()) {
			engine.stop_sound(ent);
		}

		for (auto [ent, speaker_tag] : engine.iter_leading<sky::speaker_tag>()) {
			engine.stop_sound(ent);
		}

		delete ui_mngr;
		delete chrono;
	}
	void state_game_loop::set_enabled(bool enabled)
	{
		(void)enabled;
	}
	void state_game_loop::set_level(level l){
		switch (l) {
		case level::ellipsoid:
			level_name = "assets/ellipsoid.lua";
			break;
		case level::complex:
			level_name = "assets/complex.lua";
			break;
		}
	}
}

