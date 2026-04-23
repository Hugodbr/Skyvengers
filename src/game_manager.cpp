#include "game_manager.hpp"

namespace game {
	game_manager manager = game_manager();

	//Estas 3 no se tampoco si van a hacer falta
	void game_manager::update_state()
	{
		current_state->update();
	}

	void game_manager::init_states()
	{
		current_state->init();
	}

	void game_manager::exit_states()
	{
		current_state->exit();
	}

	game_manager::game_manager()
	{
		register_components();

		init();
	}

	game_manager::~game_manager()
	{
	}

	void game_manager::init() {
		register_components();
		register_entity_components(tasy::engine::get_engine());

		//Inicializamos los estados
		main_menu = new state_main_menu();
		game_loop = new state_game_loop();

		current_state = main_menu;

		current_state->enter();
	}

	void game_manager::update() {

		current_state->update();
	}

	void game_manager::fixed_update() {
		current_state->fixed_update();
	}

	void game_manager::queue_state(state s)
	{
		switch (s) {
		case GAME:

			states_to_init.push(game_loop);
			break;

		case MENU:

			states_to_init.push(main_menu);
			break;

		default:
			break;
		}
	}

	void game_manager::queue_init_state(state)
	{
		//Creo que esta funcion podriamos eliminarla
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

		case CURRENT_STATE:
			states_to_exit.push(current_state);
			break;

		default:
			break;
		}
	}

	void game_manager::queue_restart_state(state)
	{
		//No se si esto va a hacer falta
	}

	void game_manager::swap_state()
	{
		current_state->exit();

		current_state = states_to_init.front();
		states_to_init.pop();

		current_state->init();
	}


}
