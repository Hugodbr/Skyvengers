#ifndef GAME_STATE
#define GAME_STATE

#include <tasy_engine.hpp>

namespace sky {
	class game_state {

	public:
		virtual bool init() { return true; };
		virtual void update(float delta_time) = 0;
		virtual void fixed_update(float fixed_delta_time) = 0;
		virtual void exit() {};
		virtual void set_enabled(bool enabled) { (void)enabled; };
	};
}
#endif 

