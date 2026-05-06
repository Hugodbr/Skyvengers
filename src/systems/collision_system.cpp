#include "collision_system.hpp"

#include <cmath>
#include <algorithm>

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
#include <hamilton/tasy_spatial.hpp>

#include "components/game_components.hpp"


namespace sky 
{

    collision_system::collision_system() 
    {
    }

    void collision_system::init()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto player_view = engine.iter<tasy::position&, tasy::orientation&, sky::player_tag>();
        assert(player_view.begin() != player_view.end() && "[camera_system::update_third_person_camera] NO PLAYER FOUND.");
        auto [player, player_pos_cmp, player_ori_cmp, player_tag] = *player_view.begin();
        std::cout << "player= " << player << std::endl;
    }

    void collision_system::update(float delta_time)
    {
        (void)delta_time;
    }

    void collision_system::fixed_update(float fixed_delta_time)
    {
        (void)fixed_delta_time;

        auto& ecstasy = tasy::engine::get_engine();

        for (auto [entity, p_tag, coll_cmp, acc_cmp, vel_cmp, mv_cmp] : ecstasy.iter_leading<const plane_tag&, const tasy::collision&, tasy::acceleration&, tasy::velocity&, sky::movement_descriptor>()) {

            if (coll_cmp.data.at(0).contact_type == tasy::CONTACT) {
                vel_cmp.linear = coll_cmp.data.at(0).normal * mv_cmp.bounce_vel;
                acc_cmp.linear = tasy::vec3_f32::zero;
                // std::cout << "velocity= " << vel_cmp.linear << std::endl;
            }
            // std::cout << "--end vel--" << std::endl;
        }

    }

}