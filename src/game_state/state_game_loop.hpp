#pragma once
#include <memory>

#include "game_state.hpp"
#include "systems/camera_system.hpp"
#include "systems/plane_movement_system.hpp"
#include "systems/collision_system.hpp"
#include "systems/lap_system.hpp"
#include <tasy_chrono.hpp>
#include "../visual/ui_manager.hpp"

namespace sky {

	class state_game_loop : public game_state {

	private:
		inline static std::string level_name;
		std::unique_ptr<camera_system>         cam_sys;
		std::unique_ptr<plane_movement_system> mov_sys;
		std::unique_ptr<collision_system>      coll_sys;
		std::unique_ptr<lap_system> lap_sys;
		tasy::chrono* chrono;
		tasy::entity learn_how_to_play_image;
		bool learn_htp_image_is_active;//how to play image
		inline static float time_to_show_tutorial_image = 5;

		void comunicate_end();
	public:
		ui_manager* ui_mngr;

		bool init() override;
		void update(float delta_time) override;
		void fixed_update(float fixed_delta_time) override;
		void exit() override;
		void set_enabled(bool enabled) override;
		enum level {
			ellipsoid,
			complex
		};
		static void set_level(level m);
		bool correctly_initialized = false;
	};
}


