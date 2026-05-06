#pragma once

namespace sky {

	struct player_tag {};
	struct enemy_tag {};

	// Used to set the linear and angular acceleration magnitudes for airplanes (both player and enemy)
	struct movement_descriptor {
		float linear_acc;
		float angular_acc;
		float linear_vel;
		float angular_vel;
		float bounce_vel;
	};

	struct lap_point_tag {};

	struct menu_tag {};
	struct game_tag {};

	struct ui_time_tag {};
	struct ui_laps_tag {};
	struct ui_ranking_tag {};

	struct helper_tag{};

	struct ui_menu_exit_button {};
	struct ui_menu_start_button {};
	
	struct waypoint_tag {};
	struct plane_tag {};
}
