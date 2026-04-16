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
	default:
		break;
	} 
}

void game_manager::init_state(state s)
{
	switch (s) {
	case GAME:
		game_loop->init();
		break;
	case MENU:
		main_menu->init();
		break;
	case PAUSE:
		pause->init();
		break;
	case CURRENT_STATE:
		current_state->init();
		break;
	}
}

void game_manager::exit_state(state s)
{
	switch (s) {
	case GAME:
		game_loop->exit();
		break;
	case MENU:
		main_menu->exit();
		break;
	case PAUSE:
		pause->exit();
		break;
	case CURRENT_STATE:
		current_state->exit();
		break;
	}
}

void game_manager::restart_state(state s)
{
	exit_state(s);
	init_state(s);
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

void game_manager::init()
{
	game_loop->init();
	main_menu->init();
	pause->init();
	
	queue_state(MENU);
	update_state();
}

void game_manager::update()
{
	current_state->update();
	update_state();
}

void game_manager::swap_state() {
	queued_state = previous_state;
}
