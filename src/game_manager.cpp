#include "game_manager.hpp"
namespace sky {

	game_manager* game_manager::_singleton = nullptr;

	game_manager& game_manager::get_game_manager() {
		assert(_singleton);
		return *_singleton;
	}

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
		case RESULTS:
			queued_state = results;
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
		case RESULTS:
			states_to_init.push(results);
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
		case RESULTS:
			states_to_exit.push(results);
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
		case RESULTS:
			states_to_init.push(results);
			states_to_exit.push(results);
			break;
		case CURRENT_STATE:
			states_to_init.push(current_state);
			states_to_exit.push(current_state);
			break;
		}
	}

	void game_manager::init_states()
	{
		while (!states_to_init.empty()) {
			states_to_init.front()->init();
			states_to_init.pop();
		}
	}

	void game_manager::exit_states()
	{
		while (!states_to_init.empty()) {
			states_to_init.front()->exit();
			states_to_init.pop();
		}
	}

	void game_manager::init()
	{
		assert(!_singleton);
		_singleton = new game_manager();
		
		_singleton->start();
	}

	void game_manager::release() {
		assert(_singleton);
		_singleton->exit();
		delete _singleton;
	}

	void game_manager::start() {

		game_loop = new state_game_loop();
		main_menu = new state_main_menu();
		pause = new state_pause();
		results = new state_results();

		game_loop->init();
		main_menu->init();
		pause->init();
		results->init();

		queue_state(MENU);
		update_state();
	}

	void game_manager::update()
	{
		current_state->update();

		exit_states();
		init_states();
		update_state();
	}

	void game_manager::fixed_update()
	{
		current_state->fixed_update();
	}

	void game_manager::exit()
	{
		game_loop->exit();
		main_menu->exit();
		pause->exit();

		delete game_loop;
		delete main_menu;
		delete pause;
		delete results;
	}


	void game_manager::set_state_enabled(state s, bool enabled)
	{
		switch (s) {
		case GAME:
			game_loop->set_enabled(enabled);
			break;
		case MENU:
			main_menu->set_enabled(enabled);
			break;
		case PAUSE:
			pause->set_enabled(enabled);
			break;
		case RESULTS:
			results->set_enabled(enabled);
			break;
		case CURRENT_STATE:
			current_state->set_enabled(enabled);
			break;
		}
	}

	void game_manager::swap_state() {
		queued_state = previous_state;
	}
}
