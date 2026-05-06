#include "plane_movement_system.hpp"

#include <cassert>
#include <cmath>

#include <tasy_engine.hpp>
#include <hamilton/tasy_spatial.hpp>
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_acceleration.hpp>

#include "components/game_components.hpp"


namespace sky 
{
    void plane_movement_system::init()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto player_view = engine.iter_leading<sky::player_tag>();
        assert(player_view.begin() != player_view.end() && "[plane_movement_system::update_player] NO PLAYER FOUND.");
        auto [player, player_tag] = *player_view.begin();

        engine.update_physics();
        for (auto [ent, plane] : engine.iter_leading<sky::plane_tag>()) {
            engine.set_gravity_active_for_dynamic(ent, false);
        }

        (void)engine;
    }

    void plane_movement_system::update(float delta_time)
    {
        (void)delta_time;
    }

    void plane_movement_system::fixed_update(float fixed_delta_time)
    {
        update_player(fixed_delta_time);
        update_enemy_ai(fixed_delta_time);
    }

    void plane_movement_system::update_player(float fixed_delta_time)
    {
        (void)fixed_delta_time;

        tasy::engine& engine = tasy::engine::get_engine();

        auto player_view = engine.iter<tasy::acceleration&, tasy::orientation, sky::movement_descriptor, sky::player_tag, tasy::rigidbody_dynamic, tasy::velocity>();
        assert(player_view.begin() != player_view.end() && "[plane_movement_system::update_player] NO PLAYER FOUND.");
        auto [player, player_acc_cmp, player_ori_cmp, player_mov_decr, player_tag, rb_cmp, vel_cmp] = *player_view.begin();
        
        tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(player_ori_cmp.ori));
        tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(player_ori_cmp.ori));
        tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(player_ori_cmp.ori));

        //tasy::vec3_f32 dir = (forward + up * (1 - (tasy::vec3_f32{0.0, 1.0f, 0.0f}.dot(up)))).normalized();
        //std::cout << "dot = " << dir << std::endl;
        //tasy::vec3_f32 dir = (forward + up * (1 - (tasy::vec3_f32{0.0, 0.0f, 1.0f}.dot(forward)))).normalized();
        float a = (1.0f - std::abs(tasy::vec3_f32{1.0, 0.0f, 0.0f}.dot(right.normalized())));
        //float a = ((tasy::vec3_f32{1.0, 0.0f, 0.0f}.dot(right.normalized())));
        // std::cout << "a = " << a << std::endl;
        float aux = (1.0f - std::abs(tasy::vec3_f32{ 0.0, 1.0f, 0.0f }.dot(up)));
        // std::cout << "aux = " << aux << std::endl;
        // std::cout << "----------------------------------------- " << std::endl;

        if (engine.get_key(tasy::input::Key::W)) {
            engine.add_torque(player, right * 10.0f, tasy::ACCELERATION);
        }
        if (engine.get_key(tasy::input::Key::S)) {
            engine.add_torque(player, -right * 10.0f, tasy::ACCELERATION);
        }

        if (engine.get_key(tasy::input::Key::A)) {
            engine.add_torque(player, -forward * 15.0f, tasy::ACCELERATION);

        }
        if (engine.get_key(tasy::input::Key::D)) {
            engine.add_torque(player, forward * 15.0f, tasy::ACCELERATION);
        }
        if (engine.get_key(tasy::input::Key::Space)) {

            //tasy::vec3_f32 dir_ = (forward + up * aux).normalized();
            //engine.add_force(player, dir_ * 20.0f , tasy::ACCELERATION);
            engine.add_force(player, forward * 40.0f , tasy::FORCE);
            engine.add_torque(player, -right * 3.0f * std::powf(aux * a, 4), tasy::FORCE);
        }

    }


    //WAY POINTS FOR AI 
    std::vector<tasy::vec3_f32> way_points;
    float trigger_radius = 10.0f;

    void plane_movement_system::update_enemy_ai(float fixed_delta_time)
    {
        tasy::engine& engine = tasy::engine::get_engine();

        for (auto [enemy, movement, pos, ori, acc] : engine.iter_leading<sky::movement_descriptor, tasy::position, tasy::orientation, tasy::acceleration&>()) {

            auto& race = engine.find_component<race_progress>(enemy);

            if (way_points.empty()) return;

            // --- PARAMETROS ---
            float maxTurnForce = movement.angular_acc;  // limite de giro 
            float lookAheadDist = 5.0f;                 // suavizado giro

            // --- TARGET ---
            tasy::vec3_f32 target = way_points[race.current_point];
            tasy::vec3_f32 toTarget = target - pos.pos;

            float dist = toTarget.norm();

            // Cambio de waypoint
            if (dist < trigger_radius)
            {
                race.current_point = (race.current_point + 1) % way_points.size();
            }

            // --- LOOK AHEAD un poco delante del punto real, como si predijese lo que hay despues ---
            tasy::vec3_f32 desiredDir = toTarget.normalized();
            tasy::vec3_f32 futureTarget = target + desiredDir * lookAheadDist;
            tasy::vec3_f32 finalDir = (futureTarget - pos.pos).normalized();

            // --- EJES ---
            tasy::versor_f32 q = tasy::versor_f32::from(ori.ori);

            tasy::vec3_f32 forward = tasy::forward_world_Z<float>(q);
            tasy::vec3_f32 right   = tasy::right_world_X<float>(q);
            tasy::vec3_f32 up      = tasy::up_world_Y<float>(q);

            // --- STEERING ---
            tasy::vec3_f32 steering = finalDir - forward;

            // Limitar magnitud del giro
            if (steering.norm() > 0.0001f)
            {
                steering = steering.normalized();
            }

            // --- TORQUE ---
            // EJE sobre el que giramos
            tasy::vec3_f32 turnAxis = forward.cross(finalDir);

            if (turnAxis.norm() > 0.0001f)
            {
                turnAxis = turnAxis.normalized();

                engine.add_torque(enemy, turnAxis * maxTurnForce, tasy::ACCELERATION);
            }

            // --- INCLINACION ---
            float inclination = forward.cross(finalDir).y();

            engine.add_torque(
                enemy,
                -forward * inclination * movement.angular_acc * 0.5f,
                tasy::ACCELERATION
            );
             
            // --- MOVIMIENTO HACIA DELANTE ---
            engine.add_force(
                enemy,
                forward * movement.linear_acc,
                tasy::FORCE
            );

        }

        (void)fixed_delta_time;
    }
}
