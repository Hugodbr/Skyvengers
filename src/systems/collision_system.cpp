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

        tasy::engine& engine = tasy::engine::get_engine();
        auto view = engine.iter<tasy::position, tasy::velocity&, tasy::orientation, tasy::acceleration, tasy::rigidbody_kinematic, tasy::aabb>();

        for (auto [entity, pos_cmp, vel_cmp, ori_cmp, acc_cmp, rb_cmp, aabb_cmp] : view)
		{
            auto [next_pos, next_ori] = engine.get_next_transform(entity, pos_cmp, vel_cmp, ori_cmp, acc_cmp, rb_cmp);

            tasy::vec3_f32 previous_pos = pos_cmp.pos;

            float velocity_factor = 1.2f * (std::clamp(vel_cmp.linear.norm(), 1.0f, 2.0f));

            tasy::vec3_f32 pos_dx = { next_pos.x() - previous_pos.x(), 0.0f, 0.0f };
            tasy::vec3_f32 pos_dy = { 0.0f, next_pos.y() - previous_pos.y(), 0.0f };
            tasy::vec3_f32 pos_dz = { 0.0f, 0.0f, next_pos.z() - previous_pos.z() };

            std::vector<tasy::entity> overlaps_buffer{};

            // std::cout << "collision before" <<std::endl;
            engine.check_sphere_overlap(previous_pos + pos_dx, aabb_cmp.box.x()/velocity_factor, overlaps_buffer);
            bool other_hit = false;
            for (auto e : overlaps_buffer) {
                other_hit == false ? other_hit = e != entity : other_hit;
                // std::cout << "collision checking" << (other_hit = e != entity) <<std::endl;
                // std::cout << "collision checking entt" << (entity) <<std::endl;
                // std::cout << "collision checking eeeeee" << (e) <<std::endl;
            }
            if (other_hit) {
                vel_cmp.linear.x() = -20.0f * std::signbit(vel_cmp.linear.x());
                acc_cmp.linear.x() = 0.0f;
                // std::cout << "collision motherfickser" <<std::endl;
            }

            overlaps_buffer.clear();
            engine.check_sphere_overlap(previous_pos + pos_dy, aabb_cmp.box.x()/velocity_factor, overlaps_buffer);
            other_hit = false;
            for (auto e : overlaps_buffer) {
                other_hit == false ? other_hit = e != entity : other_hit;
            }
            if (other_hit) {
                vel_cmp.linear.y() = -20.0f * std::signbit(vel_cmp.linear.y());
                acc_cmp.linear.y() = 0.0f;
                // std::cout << "collision motherfickser" <<std::endl;

            }

            overlaps_buffer.clear();
            engine.check_sphere_overlap(previous_pos + pos_dz, aabb_cmp.box.z()/velocity_factor, overlaps_buffer);
            other_hit = false;
            for (auto e : overlaps_buffer) {
                other_hit == false ? other_hit = e != entity : other_hit;
            }
            if (other_hit) {
                vel_cmp.linear.z() = -20.0f * std::signbit(vel_cmp.linear.z());
                acc_cmp.linear.z() = 0.0f;
                // std::cout << "collision motherfickser" <<std::endl;

            }
        }

    }

}