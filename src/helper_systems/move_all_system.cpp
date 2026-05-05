#include "move_all_system.hpp"

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include "components/game_components.hpp"


namespace sky {

    void move_all_system::init()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto help_view = engine.iter_leading<sky::helper_tag, tasy::position>();
        assert(help_view.begin() != help_view.end() && "[help_view] NO HELPER FOUND.");
        auto [saveme, h_cmp, pos_cmp] = *help_view.begin();

        savior_entity = saveme;
        init_pos = pos_cmp.pos;
    }

    void move_all_system::update(float delta_time)
    {
        (void)delta_time;
    }

    void move_all_system::fixed_update(float fixed_delta_time)
    {
        (void)fixed_delta_time;

        tasy::engine& engine = tasy::engine::get_engine();

        auto& c = engine.find_component<tasy::position>(savior_entity);

        if (engine.get_key(tasy::input::R)) {
            record_and_print();
        }
        if (engine.get_key(tasy::input::I)) {
            print_delta_recorded();
        }
        if (engine.get_key(tasy::input::O)) {
            print_current();
        }

        if (engine.get_key(tasy::input::Up)) {
            c.pos.y() += 0.1f;
        }
        if (engine.get_key(tasy::input::Down)) {
            c.pos.y() -= 0.1f;
        }
        if (engine.get_key(tasy::input::N)) {
            c.pos.z() += 0.1f;
        }
        if (engine.get_key(tasy::input::M)) {
            c.pos.z() -= 0.1f;
        }


    }

    void move_all_system::record_and_print()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto c = engine.find_component<tasy::position>(savior_entity);
        recorded_pos = c.pos;

        std::cout << "pos= " << recorded_pos << std::endl;
    }

    void move_all_system::print_delta_recorded()
    {
        std::cout << "deltapos= " << (recorded_pos - init_pos) << std::endl;
    }

    void move_all_system::print_current()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto c = engine.find_component<tasy::position>(savior_entity);

        std::cout << "curr pos= " << c.pos << std::endl;
    }
}
