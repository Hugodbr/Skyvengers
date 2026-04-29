#include "plane_movement_system.hpp"

#include <cassert>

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

        auto player_view = engine.iter<tasy::acceleration&, tasy::orientation, sky::movement_descriptor, sky::player_tag>();
        assert(player_view.begin() != player_view.end() && "[plane_movement_system::update_player] NO PLAYER FOUND.");
        auto [player, player_acc_cmp, player_ori_cmp, player_mov_decr, player_tag] = *player_view.begin();

        tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(player_ori_cmp.ori));

        if (engine.get_key(tasy::input::Key::W)) {
            player_acc_cmp.angular_body.x() = player_mov_decr.angular_acc;
        }
        if (engine.get_key(tasy::input::Key::S)) {
            player_acc_cmp.angular_body.x() = -player_mov_decr.angular_acc;
        }

        if (engine.get_key(tasy::input::Key::A)) {
            player_acc_cmp.angular_body.z() = -player_mov_decr.angular_acc;
        }
        if (engine.get_key(tasy::input::Key::D)) {
            player_acc_cmp.angular_body.z() = player_mov_decr.angular_acc;
        }
        if (engine.get_key(tasy::input::Key::Space)) {
            player_acc_cmp.linear += forward * player_mov_decr.linear_acc;
        }

        if (engine.get_key(tasy::input::Left)) {
            player_acc_cmp.angular_world.y() = -player_mov_decr.angular_acc;
        }
        if (engine.get_key(tasy::input::Right)) {
            player_acc_cmp.angular_world.y() = player_mov_decr.angular_acc;
        }


    }

    void plane_movement_system::update_enemy_ai(float fixed_delta_time)
    {
        tasy::engine& engine = tasy::engine::get_engine();

        for (auto [enemy, pos, ori, acc, movement] : engine.iter<tasy::position, tasy::orientation, tasy::acceleration&, sky::movement_descriptor>()) {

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
