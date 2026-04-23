#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
#include "entity_component_ids.hpp"

#include "game_manager.hpp"
#include "skyvengers_sample.hpp"

namespace game {

	//Esto es lo nuevo
	void init(tasy::engine& engine) {
		(void)engine;
		tasy::log("Hello world from Skyvengers!");
	}

	void update(tasy::engine& engine) {
		(void)engine;
		manager.update();
	}

	void fixed_update(tasy::engine& engine) {
		(void)engine;
		manager.fixed_update();
	}

	void end(tasy::engine& engine) {
		(void)engine;
		tasy::log("Goodbye world from Skyvengers!");
	}

}