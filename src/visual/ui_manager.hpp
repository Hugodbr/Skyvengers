#pragma once

#include <tasy_engine.hpp>

namespace sky {

	struct ui_manager {

		ui_manager();
		~ui_manager();

		//Setters for the different ui sections
		void set_lap(int lap_number, int max_lap);
		void set_time(double seconds_since_start);
		void set_ranking(int ranking);

	private:

		enum ui_text {
			UI_LAPS,
			UI_RANKING,
			UI_TIME,
			UI_ELEMS_COUNT
		};

		tasy::entity text_ents[UI_ELEMS_COUNT];
	};
}