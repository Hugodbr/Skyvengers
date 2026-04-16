#include "game_manager.hpp"

void game_manager::update_state()
{
	if (queued_state != nullptr) {
		// switch to queued state
		previous_state = current_state;
		current_state = queued_state;
		queued_state = nullptr;
	}
}

void game_manager::queue_state(state s)
{
	switch (s) {
	case GAME:
		queued_state = game_loop;
		break;
	case MENU:
		queued_state = main_menu;
		break;
	case PAUSE:
		queued_state = pause;
		break;
	} 
}

game_manager::game_manager()
{
	game_loop = new state_game_loop();
	main_menu = new state_main_menu();
	pause = new state_pause();
}

game_manager::~game_manager()
{
	delete game_loop;
	delete main_menu;
	delete pause;
}

void game_manager::update()
{
	current_state->update();
}

void game_manager::swap_state() {
	queued_state = previous_state;
}
