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

void game_manager::queue_init_state(state s)
{
	switch (s) {
	case GAME:
		states_to_init.push(game_loop);
		break;
	case MENU:
		states_to_init.push(main_menu);
		break;
	case PAUSE:
		states_to_init.push(pause);
		break;
	case CURRENT_STATE:
		states_to_init.push(current_state);
		break;
	}
}

void game_manager::queue_exit_state(state s)
{
	switch (s) {
	case GAME:
		states_to_exit.push(game_loop);
		break;
	case MENU:
		states_to_exit.push(main_menu);
		break;
	case PAUSE:
		states_to_exit.push(pause);
		break;
	case CURRENT_STATE:
		states_to_exit.push(current_state);
		break;
	}
}

void game_manager::queue_restart_state(state s)
{
	switch (s) {
	case GAME:
		states_to_init.push(game_loop);
		states_to_exit.push(game_loop);
		break;
	case MENU:
		states_to_init.push(main_menu);
		states_to_exit.push(main_menu);
		break;
	case PAUSE:
		states_to_init.push(pause);
		states_to_exit.push(pause);
		break;
	case CURRENT_STATE:
		states_to_init.push(current_state);
		states_to_exit.push(current_state);
		break;
	}
}

void game_manager::init_states(tasy::engine* engine)
{
	while (!states_to_init.empty()) {
		states_to_init.front()->init(engine);
		states_to_init.pop();
	}
}

void game_manager::exit_states(tasy::engine* engine)
{
	while (!states_to_init.empty()) {
		states_to_init.front()->exit(engine);
		states_to_init.pop();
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

void game_manager::init(tasy::engine* engine)
{
	game_loop->init(engine);
	main_menu->init(engine);
	pause->init(engine);
	
	queue_state(MENU);
	update_state();
}

void game_manager::update(tasy::engine* engine)
{
	current_state->update(engine);

	exit_states(engine);
	init_states(engine);
	update_state();
}

void game_manager::fixed_update(tasy::engine* engine)
{
	current_state->fixed_update(engine);
}

void game_manager::update_input(tasy::engine* engine)
{
	current_state->update_input(engine);
}

void game_manager::exit(tasy::engine* engine)
{
	game_loop->exit(engine);
	main_menu->exit(engine);
	pause->exit(engine);
}

void game_manager::swap_state() {
	queued_state = previous_state;
}
