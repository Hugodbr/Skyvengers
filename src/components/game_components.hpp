#pragma once

namespace sky {

	struct player_tag {};
	struct enemy_tag {};

	// Used to set the linear and angular acceleration magnitudes for airplanes (both player and enemy)
	struct movement_descriptor_player {
		float linear_acc;
		float angular_acc_x;
		float angular_acc_y;
		float angular_acc_z;
		float linear_vel;
		float angular_vel_x;
		float angular_vel_z;
	};

	struct movement_descriptor_enemy {
		float linear_acc;
		float angular_acc;
		float linear_vel;
		float angular_vel;
	};

	struct bounce {
		float vel;
	};

	//Used to know the progress of each plane
	struct race_progress
	{
		int current_point;
		int total_points;
		int lap;
		int rank;
		float progress;
	};
	constexpr race_progress make_race_progress_default() {
		return race_progress{
			0,0,0,0,0.0f
		};
	}

	struct menu_tag {};
	struct game_tag {};
	struct dancing_sinbad_tag {};

	struct ui_time_tag {};
	struct ui_laps_tag {};
	struct ui_ranking_tag {};

	struct ui_menu_exit_button {};
	struct ui_menu_start_button {};
	
	struct waypoint_tag 
	{
		int index;
	};
	struct plane_tag {};

	struct speaker_tag {};

	struct finish_line {
		int num_laps;
		int curr_lap;
	};
	constexpr finish_line make_finish_line(int laps) {
		return finish_line{
			laps,
			0
		};
	}

}
