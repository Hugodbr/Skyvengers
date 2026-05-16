#include "state_pause.hpp"
#include "../game_manager.hpp"
#include "../leak_detection.hpp"
namespace sky {
	void state_pause::init()
	{
	}

	void state_pause::update(float delta_time)
	{
		(void)delta_time;
	}

	void state_pause::fixed_update(float fixed_delta_time)
	{
		(void)fixed_delta_time;
	}

	void state_pause::exit()
	{
	}

	void state_pause::set_enabled(bool enabled)
	{
		(void)enabled;
	}
}