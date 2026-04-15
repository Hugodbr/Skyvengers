#ifndef GAME_STATE
#define GAME_STATE

class game_state {
protected:
	game_state* previous_state;
public:
	virtual void init() {};
	virtual void enter() {};
	virtual void update() {};
	virtual void exit() {};
};

#endif // !GAME_STATE

