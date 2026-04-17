#ifndef GAME_STATE
#define GAME_STATE
#include <tasy_engine.hpp>
class game_state {
protected:
public:
	virtual void init(tasy::engine* engine) { (void)engine; };
	virtual void update(tasy::engine* engine) { (void)engine; };
	virtual void update_input(tasy::engine* engine) { (void)engine; };
	virtual void fixed_update(tasy::engine* engine) { (void)engine; };
	virtual void exit(tasy::engine* engine) { (void)engine; };
};

#endif // !GAME_STATE

