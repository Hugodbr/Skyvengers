#include "plane_movement_system.hpp"

#include <cassert>
#include <cmath>

#include <tasy_engine.hpp>
#include <hamilton/tasy_spatial.hpp>
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_acceleration.hpp>

#include "components/game_components.hpp"
#include <tasy_game_api.hpp>
#include "../leak_detection.hpp"


namespace sky 
{
    void plane_movement_system::init()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto player_view = engine.iter_leading<sky::player_tag>();
        assert(player_view.begin() != player_view.end() && "[plane_movement_system::update_player] NO PLAYER FOUND.");
        auto [player, player_tag] = *player_view.begin();

        way_points = std::vector<tasy::vec3_f32>(0);
        for (auto [enemy, wypnt, position] : engine.iter_leading<sky::waypoint_tag, tasy::position>()) {
            way_points.push_back(position.pos);
        }

        (void)engine;
    }

    void plane_movement_system::exit()
    {
        way_points.clear();
    }

    void plane_movement_system::update(float delta_time)
    {
        (void)delta_time;
    }

    void plane_movement_system::fixed_update(float fixed_delta_time)
    {
        update_player(fixed_delta_time);
        update_enemy_ai_for_kinematic(fixed_delta_time);
    }

    void plane_movement_system::update_player(float fixed_delta_time)
    {
        (void)fixed_delta_time;

        tasy::engine& engine = tasy::engine::get_engine();

        auto player_view = engine.iter_leading<sky::player_tag, tasy::acceleration&, tasy::velocity&, tasy::orientation, sky::movement_descriptor>();
        assert(player_view.begin() != player_view.end() && "[plane_movement_system::update_player] NO PLAYER FOUND.");
        auto [player, player_tag, player_acc_cmp, player_vel_cmp, player_ori_cmp, player_mov_decr] = *player_view.begin();

        tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(player_ori_cmp.ori));
        tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(player_ori_cmp.ori));
        tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(player_ori_cmp.ori));

        // forward projection into world x
        tasy::vec3_f32 proj_fx = forward.dot(tasy::RIGHT) * tasy::RIGHT;
        // forward projection into world y
        tasy::vec3_f32 proj_fy = forward.dot(tasy::UP) * tasy::UP;
        // forward projection into world z
        tasy::vec3_f32 proj_fz = forward.dot(tasy::FORWARD) * tasy::FORWARD;

        // up projection into world y
        tasy::vec3_f32 proj_uy = up.dot(tasy::UP) * tasy::UP;

        if ((proj_fx + proj_fz).norm() > 0.5f) {
            if (engine.get_key(tasy::input::Key::W)) {
                 player_vel_cmp.angular_body.x() = -player_mov_decr.angular_vel;
            }
            if (engine.get_key(tasy::input::Key::S)) {
                 player_vel_cmp.angular_body.x() = player_mov_decr.angular_vel;
            }
        }


        if (engine.get_key(tasy::input::Key::A)) {
            player_acc_cmp.angular_world.y() = +player_mov_decr.angular_acc * 2.0f;

            if (proj_uy.y() > 0.2f) {
                player_vel_cmp.angular_body.z() = -player_mov_decr.angular_vel * 2.0f;
            }
            //else {
            //    player_vel_cmp.angular_body.z() = 0.0f;
            //}
            
        }
        else {
            if (proj_uy.y() < 0.95f && forward.cross(up).y() > 0.0f) {
                player_acc_cmp.angular_body.z() += player_mov_decr.angular_acc * 8.0f;
            }
        }

        if (engine.get_key(tasy::input::Key::D)) {
            player_acc_cmp.angular_world.y() = -player_mov_decr.angular_acc * 2.0f;

            if (proj_uy.y() > 0.2f)
                player_vel_cmp.angular_body.z() = +player_mov_decr.angular_vel * 2.0f;
            //else {
            //    player_vel_cmp.angular_body.z() = 0.0f;
            //}
            
        }
        else {
            if (proj_uy.y() < 0.95f && forward.cross(up).y() < 0.0f) {
                player_acc_cmp.angular_body.z() -= player_mov_decr.angular_acc * 8.0f;
            }
        }

        //if (engine.get_key(tasy::input::Key::Space)) {
        //}
        player_acc_cmp.linear += forward * player_mov_decr.linear_acc;



        if ((proj_fx + proj_fz).norm() < 0.99f) {
            if (proj_fy.y() > 0.0f) {
                player_acc_cmp.angular_body.x() = player_mov_decr.angular_acc * 2.0f;

            }
            else if (proj_fy.y() < 0.0f) {
                player_acc_cmp.angular_body.x() = -player_mov_decr.angular_acc * 2.0f;
            }
        }

    }

    void plane_movement_system::update_enemy_ai_for_dynamic(float fixed_delta_time)
    {
        tasy::engine& engine = tasy::engine::get_engine();

        for (auto [enemy, enemy_tag, movement, pos, ori/*, acc*/] : engine.iter_leading<sky::enemy_tag, const sky::movement_descriptor&, const tasy::position&, const tasy::orientation&/*, const tasy::acceleration&*/>()) {
            auto& race = engine.find_component<race_progress>(enemy);

            if (way_points.empty()) {
                tasy::log("WARNING: There is no way points defined");
                return;
            }

            // --- PARAMETROS ---
            float maxTurnForce = movement.angular_acc;  // limite de giro 
            float lookAheadDist = 5.0f;                 // suavizado giro

            // --- TARGET ---
            tasy::vec3_f32 target = way_points[race.current_point];
            tasy::vec3_f32 toTarget = target - pos.pos;

            //float dist = toTarget.norm();

            // Cambio de waypoint
            //if (dist < trigger_radius)
            //{
            //    race.current_point = (race.current_point + 1) % way_points.size();
            //}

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

    
    void plane_movement_system::update_enemy_ai_for_kinematic(float fixed_delta_time)
    {
        tasy::engine& engine = tasy::engine::get_engine();

        for (auto [enemy, enemy_tag, pos, accel, vel, race] : engine.iter_leading<const sky::enemy_tag, const tasy::position&, tasy::acceleration&, tasy::velocity&, sky::race_progress&>()) {
            
            if (way_points.empty()) {
                tasy::log("WARNING: There is no way points defined");
                return;
            }

            // --- TARGET ---
            tasy::vec3_f32 target = way_points[race.current_point];
            tasy::vec3_f32 toTarget = target - pos.pos;

            float dist = toTarget.norm();
            if (dist < 0.001f) continue;

            tasy::vec3_f32 desiredDir = toTarget.normalized();
            //tasy::log("Point_to_follow: " + std::to_string(desiredDir.x()) + "," + std::to_string(desiredDir.y()) + "," + std::to_string(desiredDir.z())+"\n");
            
            // --- FORWARD ACTUAL ---
            tasy::vec3_f32 currentDir;

            if (vel.linear.norm() > 0.01f)
            {
                currentDir = vel.linear.normalized();
            }
            else
            {
                currentDir = desiredDir;
            }

            // --- GIRO SUAVE ---
            float turnSpeed = 2.5f; 
            tasy::vec3_f32 newDir = (currentDir + (desiredDir - currentDir) * turnSpeed * fixed_delta_time).normalized();

            engine.look_towards_direction(enemy, newDir);

            // --- VELOCIDAD SUAVIZADA ---
            float targetSpeed = enemy_speed;
            float accelerationRate = 5.0f;

            float currentSpeed = vel.linear.norm();
            float newSpeed = currentSpeed + (targetSpeed - currentSpeed) * accelerationRate * fixed_delta_time;

            // --- NUEVO MOVIMIENTO ---
            vel.linear = newDir * newSpeed;
             
        
            //engine.look_towards_direction(enemy, desiredDir);
            //accel.linear += desiredDir * enemy_speed;
            //vel.linear = desiredDir * enemy_speed;
        }

        (void)fixed_delta_time;
    }


}
