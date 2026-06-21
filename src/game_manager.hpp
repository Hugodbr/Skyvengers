#ifndef GAME_MANAGER
#define GAME_MANAGER

#include <queue>

#include "game_state/game_state.hpp"
#include "game_state/state_main_menu.hpp"
#include "game_state/level_selection.hpp"
#include "game_state/state_game_loop.hpp"
#include "game_state/state_results.hpp"

namespace sky {

	enum state {
		GAME,
		MENU,
		LEVEL_SELECTION,
		RESULTS,
		CURRENT_STATE,
		NONE
	};

	class game_manager 
	{
	private:

		static game_manager* _singleton;

		bool components_has_been_registered = false;

		/// <summary>
		/// Registers game components
		/// </summary>
		void register_components(tasy::engine& engine);

		// States
		std::queue<game_state*> states_to_exit = {};
		std::queue<game_state*> states_to_init = {};

		game_state* queued_state = nullptr;

		game_state* current_state = nullptr;
		game_state* previous_state = nullptr;

	public:

		state_game_loop* game_loop = nullptr;
		state_main_menu* main_menu = nullptr;
		state_level_selection* level_selection= nullptr;
		state_results* results = nullptr;

		tasy::entity camera_ent;
		tasy::entity player;

		/// Basic methods for engine <-> game communication and regarding the main loop of the game
		static void init();
		static void release();

		void start();
		void update(float delta_time);
		void fixed_update(float fixed_delta_time);
		void exit();

		/// <summary>
		/// Getter for the game manager
		/// </summary>
		static game_manager& get_game_manager();

		/// <summary>
		/// Initializes the game camera
		/// </summary>
		void init_camera();

		/// <summary>
		/// Initializes the previously queued states.
		/// </summary>
		void init_states();

		/// <summary>
		/// Updates the game state to the queued state, if any.
		/// </summary>
		void update_state();

		/// <summary>
		/// Exits the previously queued states.
		/// </summary>
		void exit_states();

		/// <summary>
		/// Queues a specific state to be initialized at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_init_state(state);

		/// <summary>
		/// Adds the state to the queue.
		/// </summary>
		/// <param name="game_state">The state to be added.</param>
		void queue_init_state(game_state*);

		/// <summary>
		/// Queues a specific state to be exited at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_exit_state(state);

		/// <summary>
		/// Deletes the state to the queue.
		/// </summary>
		/// <param name="game_state">The state to be deleted.</param>
		void queue_exit_state(game_state*);

		/// <summary>
		/// Queues a specific state to be set as the active state at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_state(state);

		/// <summary>
		/// Queues a specific state to be exited and then initialized at the end of the current game loop.
		/// </summary>
		/// <param name="state">The state to be queued.</param>
		void queue_restart_state(state);

		/// <summary>
		/// Sets whether a specific state is updated during each iteration of the game loop.
		/// NOTE: Inactive states are not updated by default. This should only be used if the current physics or render state must be maintained.
		/// </summary>
		/// <param name="state">The state to be set.</param>
		/// <param name="enabled">Whether the state will be enabled.</param>
		void set_state_enabled(state, bool);

		/// <summary>
		/// Queues the previous state to be set at the end of the current game loop.
		/// </summary>
		void swap_state();
	};
}
#endif