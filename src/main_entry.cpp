namespace tasy { struct engine; }
namespace game {

	void init();
	void update();
	void fixed_update();
	void end();

	extern "C" {
		__declspec(dllexport) void init_game(tasy::engine* eng) {
			(void)eng;
			init(); }

		__declspec(dllexport) void update_game(tasy::engine* eng) {
			(void)eng;
			update(); }

		__declspec(dllexport) void fixed_update_game(tasy::engine* eng) {
			(void)eng;
			fixed_update(); }

		__declspec(dllexport) void end_game(tasy::engine* eng) {
			(void)eng;
			end(); }
	}

}