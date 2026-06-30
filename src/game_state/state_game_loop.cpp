#include "state_game_loop.hpp"

#include <cassert>

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include "game_manager.hpp"
#include "components/game_components.hpp"


namespace sky {
	bool state_game_loop::init()
	{
		correctly_initialized = false;
		tasy::engine& engine = tasy::engine::get_engine();
		if (!engine.load_level_n_unload_prior_ok(level_name)) {
			tasy::log("Could not load succesfully " + level_name + ". The game will not continue"); 
			engine.demand_exit();
			return false;
		}

		cam_sys = std::make_unique<camera_system>();
		cam_sys->init();

		auto cam_view = engine.iter_leading< tasy::camera, tasy::position&>();
		if (cam_view.begin() == cam_view.end()) {
			tasy::log("[state_game_loop::init] NO CAMERA FOUND.");
			engine.demand_exit();
			return false;
		}

		auto player_view = engine.iter_leading<sky::player_tag, tasy::position&, tasy::orientation&, tasy::aabb>();
		if (player_view.begin() == player_view.end()) {
			tasy::log("[state_game_loop::init] NO PLAYER FOUND.");
			engine.demand_exit();
			return false;
		}
		auto [player, player_tag, player_pos_cmp, player_ori_cmp, aabb] = *player_view.begin();
		game_manager::get_game_manager().player = player;

		mov_sys = std::make_unique<plane_movement_system>();
		mov_sys->init();
		coll_sys = std::make_unique<collision_system>();
		coll_sys->init();

		chrono = new tasy::chrono();
		ui_mngr = new ui_manager();

		correctly_initialized = true;

		if (!ui_mngr->init()) {
			tasy::log("Could not load UI. The game will not continue");
			engine.demand_exit();
			return false;
		}

		auto fline_view = engine.iter<finish_line&>();
		if (fline_view.begin() == fline_view.end()) {
			tasy::log("[state_game_loop::init] NO FINISH LINE FOUND.");
			engine.demand_exit();
			return false;
		}
		
		auto [fline, fl_cmp] = *fline_view.begin();

		ui_mngr->set_lap(fl_cmp.curr_lap, fl_cmp.num_laps);

		for (auto [ent, plane_tag, speaker_component] : engine.iter_leading<sky::plane_tag,tasy::speaker>()) {
			(void)speaker_component;
			engine.play_sound(ent);
		}

		for (auto [ent, speaker_tag, speaker_component] : engine.iter_leading<sky::speaker_tag, tasy::speaker>()) {
			(void)speaker_component;
			engine.play_sound(ent);
		}

		auto lhtpi = engine.instantiate_ok("assets/ui/tutorial_image.lua");
		if (lhtpi) {
			learn_how_to_play_image = *lhtpi;
			learn_htp_image_is_active = true;
		} else {
			learn_htp_image_is_active = false;
			engine.demand_exit();
			return false;
		}
		//engine.set_physics_enable(false);
		for (auto [ent, the_dancing_sinbad_tag, rendering_entity] : engine.iter_leading<sky::dancing_sinbad_tag, tasy::rendering_entity>()) {
			(void)rendering_entity;
			engine.play_animation(ent, "Dance");
		}

		return true;
	}

	void state_game_loop::update(float delta_time)
	{
		tasy::engine& engine = tasy::engine::get_engine();

		engine.audio_update();
		cam_sys->update(delta_time);
		mov_sys->update(delta_time);
		coll_sys->update(delta_time);

		auto fline_view = engine.iter<finish_line&>();
		auto [fline, fl_cmp] = *fline_view.begin();
		if (fl_cmp.curr_lap > 0) {
			ui_mngr->set_time(chrono->get_time_seconds());
			ui_mngr->set_lap(fl_cmp.curr_lap, fl_cmp.num_laps);
		}
		else {
			ui_mngr->set_time(0.0);
		}

		if (engine.get_key_up(tasy::input::Key::ENTER)) {
			game_manager::get_game_manager().queue_state(sky::RESULTS);
		}
	}

	void state_game_loop::fixed_update(float fixed_delta_time)
	{
		if (chrono->get_time_seconds() > time_to_show_tutorial_image && learn_htp_image_is_active) {
			tasy::engine::get_engine().erase_entity(learn_how_to_play_image);
			learn_htp_image_is_active = false;
		}

		cam_sys->fixed_update(fixed_delta_time);
		mov_sys->fixed_update(fixed_delta_time);
		coll_sys->fixed_update(fixed_delta_time);
	}

	void state_game_loop::exit()
	{
		///Por ahora lo dejo asi
		//if(chrono!=nullptr)
		if (correctly_initialized) {
			if (coll_sys->race_finished) {
				comunicate_end();
				state_results::set_time(chrono->get_time_milliseconds());
			}

			tasy::engine& engine = tasy::engine::get_engine();
			for (auto [ent, plane_tag] : engine.iter_leading<sky::plane_tag>()) {
				engine.stop_sound(ent);
			}

			for (auto [ent, speaker_tag] : engine.iter_leading<sky::speaker_tag>()) {
				engine.stop_sound(ent);
			}

			delete ui_mngr;
			delete chrono;
		}
	}

	void state_game_loop::set_enabled(bool enabled)
	{
		(void)enabled;
	}

	void state_game_loop::set_level(level l){
		switch (l) {
		case level::ellipsoid:
			level_name = "assets/maps/ellipsoid.lua";
			break;
		case level::complex:
			level_name = "assets/maps/complex.lua";
			break;
		}
	}

	void state_game_loop::comunicate_end()
	{
		auto& gm = game_manager::get_game_manager();
		auto& eng = tasy::engine::get_engine();
		std::array<std::string, sky::PLAYER_COUNT> podio{};
		for (auto [ent, aviones, progress] : eng.iter<const sky::plane_tag&, const sky::race_progress&>()) {

			// Calculate index
			int target_index = progress.rank - 1;

			// Check index is valid
			if (target_index < 0 || target_index >= sky::PLAYER_COUNT) {
				std::cout << "[state_game_loop::comunicate_end] INVALID PLANE RANK" << std::endl;
				continue; 
			}

			// Assign podium position
			if (ent == gm.player) {
				podio[target_index] = "Player";
			}
			else {
				podio[target_index] = "Enemigo" + std::to_string(ent - gm.player);
			}
		}
		state_results::set_podium(std::move(podio));
	}
}

