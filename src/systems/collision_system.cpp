#include "collision_system.hpp"

#include <cmath>
#include <algorithm>

#include <tasy_engine.hpp>
#include <tasy_game_api.hpp>
#include <hamilton/tasy_spatial.hpp>

#include "components/game_components.hpp"

#include "game_state/state_game_loop.hpp"
#include "../game_manager.hpp"


namespace sky 
{

    collision_system::collision_system() 
    {
    }

    void collision_system::init()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto player_view = engine.iter<tasy::position&, tasy::orientation&, sky::player_tag&>();
        assert(player_view.begin() != player_view.end() && "[camera_system::update_third_person_camera] NO PLAYER FOUND.");
        auto [player, player_pos_cmp, player_ori_cmp, player_tag] = *player_view.begin();

        int waypoint_count = 0;
        for (auto [e, tag] :
            engine.iter_leading<waypoint_tag>())
        {
            ++waypoint_count;
        }

        for (auto [e, r_p] :
            engine.iter_leading<race_progress&>())
        {
            r_p.total_points = waypoint_count;
        }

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

        for (auto [entity, p_tag, coll_cmp, acc_cmp, vel_cmp, mv_cmp] : ecstasy.iter_leading<const plane_tag&, const tasy::collision&, tasy::acceleration&, tasy::velocity&, sky::movement_descriptor>()) 
        {
            for (auto data : coll_cmp.data) {
                if (data.contact_type == tasy::CONTACT) {
                    vel_cmp.linear = data.normal * mv_cmp.bounce_vel;
                    acc_cmp.linear = tasy::vec3_f32::zero;
                }
            }
        }

        for (auto [entity, wp_tag,coll_cmp]: ecstasy.iter<waypoint_tag&, const tasy::collision>())
        {
            for (auto data : coll_cmp.data)
            {
                if (!ecstasy.has_component<sky::race_progress>(data.other_entity)) continue;

                race_progress& r_p = ecstasy.find_component<sky::race_progress>(data.other_entity);
                if (data.contact_type == tasy::TRIGGER_ENTER && r_p.current_point == wp_tag.index) {
                    {
                        if (ecstasy.has_component<finish_line>(entity) && ecstasy.has_component<player_tag>(data.other_entity)) {
                            finish_line& fl_cmp = ecstasy.find_component<sky::finish_line>(entity);
                            fl_cmp.curr_lap++;
                            if (fl_cmp.curr_lap > fl_cmp.num_laps) {
                                auto& gm = sky::game_manager::get_game_manager();
                                gm.queue_state(sky::state::RESULTS);
                            }
                        }
                        r_p.current_point = (r_p.current_point + 1) % r_p.total_points;
                        if (r_p.current_point == 0) ++r_p.lap;
                    }
                }
            }
        }

        //auto fline_view = ecstasy.iter<finish_line&, const tasy::collision>();

        //if (fline_view.begin() != fline_view.end()) 
        //{
        //    auto [fline, fl_cmp, coll_cmp] = *fline_view.begin();

        //    for (auto data : coll_cmp.data)
        //    {
        //        if (!ecstasy.has_component<sky::player_tag>(data.other_entity)) continue;

        //        race_progress r_p = ecstasy.find_component<sky::race_progress>(data.other_entity);
        //        if ( r_p.current_point == 0 && data.contact_type == tasy::TRIGGER_EXIT) {

        //            fl_cmp.curr_lap++;
        //            if (fl_cmp.curr_lap > fl_cmp.num_laps) {
        //                auto& gm = sky::game_manager::get_game_manager();
        //                gm.queue_state(sky::state::RESULTS);
        //            }
        //        }
        //    }
        //}

    }

}