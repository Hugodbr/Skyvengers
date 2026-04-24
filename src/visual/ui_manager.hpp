#pragma once
#include <tasy_engine.hpp>
namespace sky {
	struct ui_manager {
		ui_manager();
		~ui_manager();
		void set_lap(int lap_number, int max_lap);
		void set_time(int seconds_since_start);
		void set_ranking(int ranking);
	private:
		void initialize_laps();
		void initialize_ranking();
		void initialize_time();
		enum ui_text {
			UI_LAPS,
			UI_RANKING,
			UI_TIME,
			UI_ELEMS_COUNT
		};

		tasy::engine& engine = tasy::engine::get_engine();
		tasy::entity text_ents[ui_text::UI_ELEMS_COUNT];
		tasy::panel text_panel;
	};
}