#ifndef GAME_STATE
#define GAME_STATE
#include <tasy_engine.hpp>
namespace sky {
	class game_state {
	protected:
	public:
		virtual void init() {};
		virtual void enter() {};
		virtual void update(float delta_time) = 0;
		virtual void fixed_update(float fixed_delta_time) = 0;
		virtual void exit() {};
		virtual void set_enabled(bool enabled) { (void)enabled; };
	};
}
#endif // !GAME_STATE

