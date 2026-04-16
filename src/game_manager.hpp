#ifndef GAME_MANAGER
#define GAME_MANAGER
#include "game_state/game_state.hpp"
#include "game_state/state_game_loop.hpp"
#include "game_state/state_main_menu.hpp"
#include "game_state/state_pause.hpp"

enum state {
	GAME,
	MENU,
	PAUSE,
	CURRENT_STATE,
	NONE
};
class game_manager {
private:

	state queued_state = NONE;

	game_state* current_state = nullptr;
	game_state* previous_state = nullptr;

	state_game_loop* game_loop = nullptr;
	state_main_menu* main_menu = nullptr;
	state_pause* pause = nullptr;

	/// <summary>
	/// Updates the game state to the queued state, if any.
	/// </summary>
	void update_state();


public:
	game_manager();
	~game_manager();

	void init();

	/// <summary>
	/// Queues a specific state to be set at the end of the current game loop.
	/// </summary>
	/// <param name="state">The state to be queued.</param>
	void queue_state(state);

	/// <summary>
	/// Resets a specific state, calling its exit() and init() methods.
	/// </summary>
	/// <param name="s">The state to reset.</param>
	void restart_state(state);

	void init_state(state);
	void exit_state(state);

	game_state* get_state(state);
	
	/// <summary>
	/// Queues the previous state to be set at the end of the current game loop.
	/// </summary>
	void swap_state();

	void init();
	void update();
};

#endif