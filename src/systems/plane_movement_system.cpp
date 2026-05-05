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

    void plane_movement_system::update_enemy_ai(float fixed_delta_time)
    {
        tasy::engine& engine = tasy::engine::get_engine();

        for (auto [enemy, movement, pos, ori, acc] : engine.iter_leading<sky::movement_descriptor, tasy::position, tasy::orientation, tasy::acceleration&>()) {

            //if (lap_points.empty()) return;

            //// --- PARAMETROS ---
            //////float dt = delta_time (usamos??)
            ////float rotSpeed = rot_speed_kin_vel; // velocidad de giro
            ////float moveSpeed = speed_kin;        // velocidad hacia delante
            //float maxTurnRate = 2.0f;           // limite de giro 
            //float lookAheadDist = 5.0f;         // suavizado giro

            //// --- TARGET ---
            //tasy::vec3_f32 target = lap_points[current_point];
            //tasy::vec3_f32 toTarget = target - pos.pos;

            //float dist = toTarget.norm();

            //// Cambio de lap_points
            //if (dist < trigger_radius)
            //{
            //    current_point = (current_point + 1) % lap_points.size();
            //}

            //// --- LOOK AHEAD un poco delante del punto real, como si predijese lo que hay despues ---
            //tasy::vec3_f32 desiredDir = toTarget.normalized();
            //tasy::vec3_f32 futureTarget = target + desiredDir * lookAheadDist;
            //tasy::vec3_f32 finalDir = (futureTarget - pos.pos).normalized();

            //// --- FORWARD ACTUAL ---
            //tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));

            //// --- STEERING ---
            //tasy::vec3_f32 steering = finalDir - forward;

            //// Limitar magnitud del giro
            //if (steering.norm() > maxTurnRate)
            //{
            //    steering = steering.normalized() * maxTurnRate;
            //}

            //// --- NUEVA DIRECCION SUAVIZADA ---
            //tasy::vec3_f32 newForward = forward + steering * movement.angular_acc;
            //newForward = newForward.normalized();

            //// --- ACTUALIZAR ROTACION ---
            //tasy::versor_f32 newOri = tasy::versor_look_z_up_lh(newForward, { 0,1,0 });
            //ori.ori = newOri.into();

            //// Esto se encarga físicas:
            ////// --- MOVIMIENTO HACIA DELANTE ---
            ////pos.pos += newForward * moveSpeed * deltaTime;


            ////El giro roto de antes
            ////FIXME!
            ////Giro suave
            //tasy::vec3_f32 newForward = forward + (desiredDir - forward) * movement.angular_acc;
            //newForward.normalized();

            ////Rotacion No se si esta bien.. no me entero con los nombres de los quat
            //tasy::versor_f32 newOri = tasy::versor_look_z_up_lh(newForward, tasy::vec3_f32{ 0,1,0 });
            //ori.ori = newOri.into();

            ////Avanza
            //acc.linear += -newForward * movement.linear_acc;
        }

        (void)fixed_delta_time;
    }
}
