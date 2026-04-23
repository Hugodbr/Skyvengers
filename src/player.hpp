//#pragma once
//#include <array>
//#include <tasy_engine.hpp>
//#include <hamilton/tasy_spatial.hpp>
//
//#include "entity_component_ids.hpp"
//#include "game_components.hpp"
//
//#pragma once
//#include <vector>
//#include <tasy_engine.hpp>
//
//class Npc
//{
//public:
//    tasy::entity entity;
//
//    std::vector<tasy::vec3_f32> lap_points;
//    int current_point = 0;
//    
//    //Es posible que esto luego lo cambiemos a sensors
//    float trigger_radius = 25.0f;
//
//    float speed_kin = 20.0f; // m/s
//    float rot_speed_kin = 15.0f; // m/s
//    float linear_damping_coef = 0.1f; // 0 => 100% damping
//    float angular_damping_coef = 0.1f;
//    float final_height = 1.0f; // meters // the height I want the model to have 
//
//    float speed_kin_vel = 1.0f; // m/s
//    float rot_speed_kin_vel = 2.0f; // m/s
//
//    void init_enemy(tasy::entity e)
//    {
//        entity = e;
//
//        //Esto se carga desde lua...
//        lap_points = {
//            { 0, 10, 0 },
//            { 100, 10, 0 },
//            { 100, 10, 100 },
//            { 0, 10, 100 }
//        };
//    }
//
//    void update_npc_movement(tasy::engine* engine, float dt)
//    {
//        auto& pos = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, entity);
//        auto& ori = engine->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, entity);
//        auto& acc = engine->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, entity);
//
//        tasy::vec3_f32 target = lap_points[current_point];
//        tasy::vec3_f32 toTarget = target - pos.pos;
//
//        float dist = toTarget.length();
//
//        // Cambio de lap_points
//        if (dist < trigger_radius)
//        {
//            current_point = (current_point + 1) % lap_points.size();
//        }
//
//        // Direccion
//        tasy::vec3_f32 desiredDir = toTarget.normalized();
//
//        // Forward actual
//        tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
//
//        // Giro suave
//        tasy::vec3_f32 newForward = forward + (desiredDir - forward) * rot_speed_kin_vel * dt;
//        newForward.norm();
//
//        // Rotacion
//        tasy::versor_f32 newOri = tasy::look_rotation(newForward, { 0,1,0 });
//        ori.ori = newOri.to_quat();
//
//        // Avanza
//        acc.linear += -newForward * speed_kin;
//    }
//};