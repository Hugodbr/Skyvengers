#ifndef GAME_MANAGER
#define GAME_MANAGER
#include "game_state/game_state.hpp"
#include "game_state/state_main_menu.hpp"
#include "game_state/state_pause.hpp"
#include "game_state/state_game_loop.hpp"

#include "entity_component_ids.hpp"

#include <queue>

namespace game {

	enum state {
		GAME,
		MENU,
		PAUSE,
		CURRENT_STATE,
		NONE
	};
	class game_manager {
	private:
		std::queue<game_state*> states_to_exit = {};
		std::queue<game_state*> states_to_init = {};

		tasy_maybe_unused game_state* queued_state = nullptr;

		game_state* current_state = nullptr;
		tasy_maybe_unused game_state* previous_state = nullptr;

		state_main_menu* main_menu = nullptr;
		state_game_loop* game_loop = nullptr;
		tasy_maybe_unused state_pause* pause = nullptr;

		/// <summary>
		/// Updates the game state to the queued state, if any.
		/// </summary>
		void update_state();

		/// <summary>
		/// Initializes the previously queued states.
		/// </summary>
		void init_states();

		/// <summary>
		/// Exits the previously queued states.
		///	</summary>
		void exit_states();
	public:
		game_manager();
		~game_manager();

		void init();
		void update();
		void fixed_update();

		/// <summary>
		/// Queues a specific state to be set as the active state at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_state(state);

		/// <summary>
		/// Queues a specific state to be initialized at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_init_state(state);

		/// <summary>
		/// Queues a specific state to be exited at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_exit_state(state);

		/// <summary>
		/// Queues a specific state to be exited and then initialized at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_restart_state(state);

		/// <summary>
		/// Queues the previous state to be set at the end of the current game loop.
		/// </summary>
		void swap_state();

	};
	extern game_manager manager;
}


#endif