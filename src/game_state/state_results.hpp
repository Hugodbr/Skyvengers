#ifndef STATE_RESULTS
#define STATE_RESULTS

#include "game_state.hpp"

namespace sky {
class state_results : public game_state {
private:

	tasy::entity first;
	tasy::entity second;
	tasy::entity third;
	tasy::entity fourth;
	tasy::entity fifth;
	tasy::entity back_button;
	tasy::entity exit_button;

	tasy::panel back_panel;
	tasy::panel button_panel;
	tasy::panel stats_panel;

	//Hay que definir un vector en el juego para las posiciones. 
	//Este coge el vector y usa los nombres
	void create_pos(tasy::entity* entity, tasy::vec2_f32 pos, tasy::vec2_f32 size);

public:
	void init() override;
	void update(float delta_time) override;
	void fixed_update(float fixed_delta_time) override;
	void exit() override;
	void set_enabled(bool enabled) override;
};
}

#endif