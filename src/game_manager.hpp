#ifndef GAME_MANAGER
#define GAME_MANAGER
#include "game_state/game_state.hpp"
#include "game_state/state_game_loop.hpp"
#include "game_state/state_main_menu.hpp"
#include "game_state/state_pause.hpp"

enum state {
	GAME,
	MENU,
	PAUSE
};
class game_manager {
private:

	game_state* queued_state = nullptr;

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

	/// <summary>
	/// Queues a specific state to be set at the end of the current game loop.
	/// </summary>
	/// <param name="state">The state to be queued.</param>
	void queue_state(state);
	
	/// <summary>
	/// Queues the previous state to be set at the end of the current game loop.
	/// </summary>
	void swap_state();

	void init();
	void update();
};

#endif