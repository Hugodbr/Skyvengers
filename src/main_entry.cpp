//namespace tasy { struct engine; }
//namespace game {
//
//	void init(tasy::engine& engine);
//	void update(tasy::engine& engine);
//	void fixed_update(tasy::engine& engine);
//	void end(tasy::engine& engine);
//
//	extern "C" {
//		__declspec(dllexport) void init_game(tasy::engine* eng) {
//			init(*eng); 
//		}
//
//		__declspec(dllexport) void update_game(tasy::engine* eng) {
//			update(*eng); 
//		}
//
//		__declspec(dllexport) void fixed_update_game(tasy::engine* eng) {
//			fixed_update(*eng); 
//		}
//
//		__declspec(dllexport) void end_game(tasy::engine* eng) {
//			end(*eng); 
//		}
//	}
//
//}