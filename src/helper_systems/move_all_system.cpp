#include "move_all_system.hpp"

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>

#include "components/game_components.hpp"
#include "../leak_detection.hpp"


namespace sky {

    void move_all_system::init()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto help_view = engine.iter_leading<sky::helper_tag, tasy::position>();
        assert(help_view.begin() != help_view.end() && "[help_view] NO HELPER FOUND.");
        auto [saveme, h_cmp, pos_cmp] = *help_view.begin();

        savior_entity = saveme;
        init_pos = pos_cmp.pos;

        //auto& coll = engine.find_component<tasy::collider_box>(savior_entity);
        //init_half_size = coll.half_extends;
    }

    void move_all_system::update(float delta_time)
    {
        tasy::engine& engine = tasy::engine::get_engine();

        //if (!engine.get_key(tasy::input::Key::L)) return;

        (void)delta_time;
        auto [cam_ent, cam] = *engine.iter_leading<tasy::camera>().begin();
        for (auto [ent, wi] : engine.iter_leading<tasy::world_image>()) {
            engine.look_towards_entity(ent, cam_ent);
        }
    }

    void move_all_system::fixed_update(float dt)
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto player_view = engine.iter_leading<sky::player_tag>();
        assert(player_view.begin() != player_view.end() && "[plane_movement_system::update_player] NO PLAYER FOUND.");
        auto [player, player_tag] = *player_view.begin();

        engine.find_component<tasy::aabb>(player).box;

        //std::cout << "size= " << engine.find_component<tasy::aabb>(player).box * engine.find_component<tasy::collider_box>(player).half_extends << std::endl;
        //std::cout << "sizeBOX= " << engine.find_component<tasy::collider_box>(player).half_extends << std::endl;

        auto& c = engine.find_component<tasy::position>(savior_entity);
        auto& scale = engine.find_component<tasy::scale>(savior_entity);
        //auto& coll = engine.find_component<tasy::collider_box>(savior_entity);

        if (engine.get_key(tasy::input::R)) {
            record_and_print();
        }
        if (engine.get_key(tasy::input::I)) {
            print_delta_recorded();
        }
        if (engine.get_key(tasy::input::P)) {
            print_current();
        }

        if (engine.get_key(tasy::input::N)) {
            c.pos.y() += ms*dt;
        }
        if (engine.get_key(tasy::input::M)) {
            c.pos.y() -= ms*dt;
        }
        if (engine.get_key(tasy::input::Left)) {
            c.pos.z() += ms * dt;
        }
        if (engine.get_key(tasy::input::Right)) {
            c.pos.z() -= ms * dt;
        }
        if (engine.get_key(tasy::input::Up)) {
            c.pos.x() += ms * dt;
        }
        if (engine.get_key(tasy::input::Down)) {
            c.pos.x() -= ms * dt;
        }
        if (engine.get_key(tasy::input::X)) {
            if (engine.get_key(tasy::input::LControl)) {
                scale.scale.x() += ms * dt;
            }
            else {
                scale.scale.x() -= ms * dt;
            }
        }
        if (engine.get_key(tasy::input::Y)) {
            if (engine.get_key(tasy::input::LControl)) {
                scale.scale.y() += ms * dt;
            }
            else {
                scale.scale.y() -= ms * dt;
            }
        }
        if (engine.get_key(tasy::input::Z)) {
            if (engine.get_key(tasy::input::LControl)) {
                scale.scale.z() += ms * dt;
            }
            else {
                scale.scale.z() -= ms * dt;
            }
        }

        //if (engine.get_key_up(tasy::input::T)) {
        //    coll.half_extends += tasy::vec3_f32{ 1.0f, 0.0f, 0.0f } * 0.1f;
        //}
        //if (engine.get_key_up(tasy::input::Y)) {
        //    coll.half_extends -= tasy::vec3_f32{ 1.0f, 0.0f, 0.0f } * 0.1f;
        //}
        //if (engine.get_key_up(tasy::input::G)) {
        //    coll.half_extends += tasy::vec3_f32{ 0.0f, 1.0f, 0.0f } * 0.1f;
        //}
        //if (engine.get_key_up(tasy::input::H)) {
        //    coll.half_extends -= tasy::vec3_f32{ 0.0f, 1.0f, 0.0f } * 0.1f;
        //}
        //if (engine.get_key_up(tasy::input::V)) {
        //    coll.half_extends += tasy::vec3_f32{ 0.0f, 0.0f, 1.0f } * 0.1f;
        //}
        //if (engine.get_key_up(tasy::input::B)) {
        //    coll.half_extends -= tasy::vec3_f32{ 0.0f, 0.0f, 1.0f } * 0.1f;
        //}


    }

    void move_all_system::record_and_print()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto c = engine.find_component<tasy::position>(savior_entity);
        auto s = engine.find_component<tasy::scale>(savior_entity);
        recorded_pos = c.pos;
        recorded_scale = s.scale;

        std::cout << "pos= " << recorded_pos << " scale=" << recorded_scale << std::endl;
    }

    void move_all_system::print_delta_recorded()
    {
        std::cout << "deltapos= " << (recorded_pos - init_pos) << std::endl;

        tasy::engine& engine = tasy::engine::get_engine();
        auto& coll = engine.find_component<tasy::collider_box>(savior_entity);

        std::cout << "deltacol= " << (coll.half_extends - init_half_size) << std::endl;

    }

    void move_all_system::print_current()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto c = engine.find_component<tasy::position>(savior_entity);

        std::cout << "curr pos= " << c.pos << std::endl;

        auto s = engine.find_component<tasy::scale>(savior_entity);

        std::cout << "curr scalec= " << s.scale << std::endl;
    }
}
