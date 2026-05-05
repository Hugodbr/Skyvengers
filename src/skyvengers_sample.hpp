#include <hamilton/tasy_spatial.hpp>
#include <tasy_engine.hpp>

#include <iostream>
#include <vector>

namespace sky
{
    tasy::entity player;
    tasy::entity enemy;
    tasy::entity floor;

    namespace kinematic
    {
        // GLOBALS FOR KIN
        float linear_acc = 50.0f; //
        float rot_acc = 5.0f; //
        float linear_damping_coef = 0.1f; // 0 => 100% damping
        float angular_damping_coef = 0.1f;

        float final_height = 1.0f; // meters // the height I want the model to have 

        //VARIABLES FOR NPCs
        std::vector<tasy::vec3_f32> lap_points;
        int current_point = 0;
        //Es posible que esto luego lo cambiemos a sensors
        float trigger_radius = 25.0f;

        //Declaracion anticipada por organizacion
        inline void update_enemy_ai(tasy::engine* engine);


        inline void init(tasy::engine* engine)
        {
            (void)engine;
            //Esto estaba commented before
            /////////////////////////////*
            ////////////////////////////engine.load_level("assets/demo.lua");

            ////////////////////////////bool passed = false;
            ////////////////////////////for (auto [id, rb] : engine.iter_leading<tasy::rigidbody_kinematic>(tasy::ecs::RB_KINEMATIC_CMP_ID)) {
            ////////////////////////////    tasy::debugbreak_fail_if(passed, "Should only be one camera at this point");
            ////////////////////////////    passed = true;
            ////////////////////////////    player = id;
            ////////////////////////////}
            ////////////////////////////passed = false;
            ////////////////////////////for (auto [id, rb] : engine.iter_leading<tasy::rigidbody_static>(tasy::ecs::RB_STATIC_CMP_ID)) {
            ////////////////////////////    tasy::debugbreak_fail_if(passed, "Should only be one rb static at this point");
            ////////////////////////////    passed = true;
            ////////////////////////////    floor = id;
            ////////////////////////////}
            /////////////////////////////*/
            // ===========================================================================================
            // PLAYER
            // ===========================================================================================
            //player = engine->create_entity_with_transform();
            ////auto& render_player = engine->find_component<tasy::rendering_entity>(tasy::ecs::RENDERING_ENTITY_CMP_ID, player);
            ////engine->toggle_rendering_entity_visibility(player);
            //engine->add_component<tasy::rendering_entity>(player, "assets/3D/planes/planeG.mesh");
            //auto aabb_player = engine->get_AABB_size(player);
            //std::cout << "aabb player: " << aabb_player << std::endl;
            //auto& scale_player = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, player);
            //std::cout << "original scale player: " << scale_player.scale << std::endl;
            //// If I want it to have height 1
            //// If scale.x = scale.y = scale.z the model has original proportions
            //// The following operation on scale (scale/scalar) implies conserved porportions:
            //std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            //scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            //std::cout << "scale / float player: " << scale_player.scale << std::endl;
            //std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;

            //// Set rb parameters
            //tasy::rigidbody_kinematic rb_kinematic = tasy::make_rigidbody_kinematic_default();
            //rb_kinematic.linear_damping_coef = linear_damping_coef;
            //rb_kinematic.angular_damping_coef = angular_damping_coef;
            //engine->add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);

            //// Collider box created without passing parameters creates box of AABB size * SCALE => current box size
            //engine->add_component<tasy::collider_box>(player);
            //auto& coll_box_player = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, player);
            //std::cout << "player collider half: " << coll_box_player.half_extends << std::endl;
            //std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

            //// Set a position for the player
            //auto& pos_player = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, player);
            //pos_player.pos = { -60.0f, 20.0f, 0.0f };

            ////add a particle generator to player
            //tasy::particle_generator pgdata = { tasy::particle_generator::et_point, tasy::particle_generator::PT_STAR, true, 1000 };
            //pgdata.particles_per_second = 100;
            //pgdata.emision_direction = { 0,0,1 };
            //pgdata.active = true;
            //pgdata.angle = 20.0f;
            //pgdata.force_for_particles_per_second = { 0,0,0 };
            //pgdata.particle_size = { 0.1f,0.1f };
            //pgdata.particle_max_initial_size = 3;
            //pgdata.particle_min_initial_size = 0.5f;
            //pgdata.particle_generates_with_random_rotation = true;
            //pgdata.start_spectrum_initial_color = { 0.5f,0,0,1 };
            //pgdata.end_spectrum_initial_color = { 1.0f,0,0,1 };
            //pgdata.time_to_live = 2;
            //pgdata.particles_initial_velocity = 10.0f;

            //engine->add_component<tasy::particle_generator>(player, pgdata);


            std::cout << "---END PLAYER---" << std::endl;
            // tasy::debugbreak_fail_message("Falta mover todo esto a un lua y cargarlo desde ah�");
        }

        inline void fixed_update(tasy::engine* engine) {

            // ===========================================================================================
            // PLAYER
            // ===========================================================================================

            // Gravity
            //auto& acc_player = engine->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
            //acc_player.linear += { 0.0f, -9.8f, 0.0f };

            auto& ori = engine->find_component<tasy::orientation>(player);
            //auto& vel = engine.find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
            auto& acc = engine->find_component<tasy::acceleration>(player);

            tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
            acc.linear += forward * linear_acc;
            //std::cout << "acc ? " << acc.linear << std::endl;
            
            // ===========================================================================================
            // NPCs
            // ===========================================================================================

            // Gravity
            //auto& acc_enemy = engine->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, enemy);
            //acc_enemy.linear += { 0.0f, -9.8f, 0.0f };

            auto& ori_enemy = engine->find_component<tasy::orientation>(enemy);
            //auto& vel_enemy = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, enemy);
            auto& acc_enemy = engine->find_component<tasy::acceleration>(enemy);

            tasy::vec3_f32 forward_enemy = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori_enemy.ori));
            acc_enemy.linear += -forward_enemy * 12.0f;
            //std::cout << "acc_enemy ? " << acc_enemy.linear << std::endl;

            //Movimiento
            update_enemy_ai(engine);

        }
        inline void create_map() {            
            tasy::engine& engine = tasy::engine::get_engine();

            try {
                engine.load_level("assets/demo.lua");
            }
            catch (const std::exception& e) {
                tasy::log(std::string("ERROR FATAL DE LUA: ") + e.what());
            }

            int i = 0;
            for (auto [ent, aabb] : engine.iter_leading<tasy::aabb>()) {
                std::cout << "found aabb current_count: " << i<<'\n';
            }

            //tasy::unimplemented_fail("Faltan meter los muros en el .lua");

            //tasy::engine::get_engine().load_level("assets/maps/cube_map.lua");

            //tasy::engine& engine = tasy::engine::get_engine();
            //// STATIC FLOOR
            //floor = engine.create_entity_with_transform();
            //engine.add_component<tasy::rendering_entity>(floor, "cube.mesh");
            //auto aabb_floor = engine.get_AABB_size(floor);
            //auto& scale_floor = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, floor);
            //scale_floor.scale /= aabb_floor.x();
            //scale_floor.scale *= tasy::vec3_f32{ 193.0f, 3.0f, 193.0f };
            //engine.add_component<tasy::rigidbody_static>(floor);
            //engine.add_component<tasy::collider_box>(floor);
            //// Set a position for the floor
            //auto& pos_floor = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, floor);
            //pos_floor.pos = { 0.0f, -8.5f, 0.0f };

            //// STATIC CEIL
            //tasy::entity ceil = engine.create_entity_with_transform();
            ////engine.add_component<tasy::rendering_entity>(ceil, "cube.mesh");
            //auto& scale_ceil = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, ceil);
            ////auto aabb_ceil = engine.get_AABB_size(ceil);
            ////scale_ceil.scale /= aabb_ceil.x();
            //scale_ceil.scale *= tasy::vec3_f32{ 193.0f, 3.0f, 193.0f };

            //engine.add_component<tasy::rigidbody_static>(ceil);
            //tasy::collider_box cb = tasy::make_collider_box_default();
            //cb.half_extends = scale_ceil.scale / 2.0f;
            //engine.add_component<tasy::collider_box>(ceil, cb);

            //// Set a position for the ceil
            //auto& pos_ceil = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ceil);
            //pos_ceil.pos = { 0.0f, 36.0f, 0.0f };

            //// STATIC CENTER
            //tasy::entity center = engine.create_entity_with_transform();
            //engine.add_component<tasy::rendering_entity>(center, "cube.mesh");
            //auto& scale_center = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, center);
            //auto aabb_center = engine.get_AABB_size(center);
            //scale_center.scale /= aabb_center.x();
            //scale_center.scale *= tasy::vec3_f32{ 73.0f, 44.5f, 104.0f };

            //engine.add_component<tasy::rigidbody_static>(center);
            //engine.add_component<tasy::collider_box>(center);

            //// Set a position for the center
            //auto& pos_center = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, center);
            //pos_center.pos = { 0.0f, 16.0f, 0.0f };

            //// STATIC WALLS 1
            //tasy::entity wall1 = engine.create_entity_with_transform();
            //engine.add_component<tasy::rendering_entity>(wall1, "cube.mesh");
            //auto& scale_wall1 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall1);
            //auto aabb_wall1 = engine.get_AABB_size(wall1);
            //scale_wall1.scale /= aabb_wall1.x();
            //scale_wall1.scale *= tasy::vec3_f32{ 9.0f, 44.5f, 194.0f };

            //engine.add_component<tasy::rigidbody_static>(wall1);
            //engine.add_component<tasy::collider_box>(wall1);

            //// Set a position for the wall1
            //auto& pos_wall1 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall1);
            //pos_wall1.pos = { 91.0f, 16.0f, 0.0f };

            //// STATIC WALLS 2
            //tasy::entity wall2 = engine.create_entity_with_transform();
            //engine.add_component<tasy::rendering_entity>(wall2, "cube.mesh");
            //auto& scale_wall2 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall2);
            //auto aabb_wall2 = engine.get_AABB_size(wall2);
            //scale_wall2.scale /= aabb_wall2.x();
            //scale_wall2.scale *= tasy::vec3_f32{ 9.0f, 44.5f, 194.0f };

            //engine.add_component<tasy::rigidbody_static>(wall2);
            //engine.add_component<tasy::collider_box>(wall2);

            //// Set a position for the wall2
            //auto& pos_wall2 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall2);
            //pos_wall2.pos = { -91.0f, 16.0f, 0.0f };

            //// STATIC WALLS 3
            //tasy::entity wall3 = engine.create_entity_with_transform();
            //engine.add_component<tasy::rendering_entity>(wall3, "cube.mesh");
            //auto& scale_wall3 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall3);
            //auto aabb_wall3 = engine.get_AABB_size(wall3);
            //scale_wall3.scale /= aabb_wall3.x();
            //scale_wall3.scale *= tasy::vec3_f32{ 194.0f, 44.5f, 9.0f };

            //engine.add_component<tasy::rigidbody_static>(wall3);
            //engine.add_component<tasy::collider_box>(wall3);

            //// Set a position for the wall3
            //auto& pos_wall3 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall3);
            //pos_wall3.pos = { 0.0f, 16.0f, -91.0f };

            //// STATIC WALLS 4
            //tasy::entity wall4 = engine.create_entity_with_transform();
            //engine.add_component<tasy::rendering_entity>(wall4, "cube.mesh");
            //auto& scale_wall4 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall4);
            //auto aabb_wall4 = engine.get_AABB_size(wall4);
            //scale_wall4.scale /= aabb_wall4.x();
            //scale_wall4.scale *= tasy::vec3_f32{ 194.0f, 44.5f, 9.0f };

            //engine.add_component<tasy::rigidbody_static>(wall4);
            //engine.add_component<tasy::collider_box>(wall4);

            //// Set a position for the wall4
            //auto& pos_wall4 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall4);
            //pos_wall4.pos = { 0.0f, 16.0f, 91.0f };
            //

            // ===========================================================================================
            // CIRCUIT // ESTO LO LEEREMOS DE LUA MAS ADELANTE
            // ===========================================================================================
            //lap_points = {
            //{ 0, 10, 0 },
            //{ 100, 10, 0 },
            //{ 100, 10, 100 },
            //{ 0, 10, 100 }
            //};

            //tasy::debugbreak_fail_message("Falta meter toda esta funci�n en un lua y cargarlo desde ah�");
        }

        inline void update_enemy_ai(tasy::engine* engine)
        {
            (void)engine;
            //Como no funciona nada en el juego, voy a programar todo el comentarios. 
            //Por favor.. arreglad ya esto, y meted el singleton, tio...


            // Con giro suave como sugirio Hugo (creo)

            //// --- POS Y ORI ---
            //auto& pos = engine->find_component<tasy::position>(enemy);
            //auto& ori = engine->find_component<tasy::orientation>(enemy);
            ////auto& acc = engine->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, enemy);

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
            //tasy::vec3_f32 newForward = forward + steering * rot_speed_kin_vel;
            //newForward = newForward.normalized();

            //// --- ACTUALIZAR ROTACION ---
            //tasy::versor_f32 newOri = tasy::versor_look_z_up_lh(newForward, { 0,1,0 });
            //ori.ori = newOri.into();

            //// --- MOVIMIENTO HACIA DELANTE ---
            //pos.pos += newForward * moveSpeed * deltaTime;


            //El giro roto de antes
            // FIXME!
            // Giro suave
            //tasy::vec3_f32 newForward = forward + (desiredDir - forward) * rot_speed_kin_vel;
            //newForward.normalized();

            // Rotacion No se si esta bien.. no me entero con los nombres de los quat
            //tasy::versor_f32 newOri = tasy::versor_look_z_up_lh(newForward, tasy::vec3_f32{ 0,1,0 });
            //ori.ori = newOri.into();

            // Avanza
            //acc.linear += -newForward * speed_kin;
        }

        inline void create_waypoints() 
        {
            //tasy::engine& engine = tasy::engine::get_engine();


            //std::vector<std::pair<tasy::entity, tasy::vec3_f32>> way_points{};

            //int num_waypoints = 8;
            //tasy::vec3_f32 way_pos[8] = {
            //    {-62.031483f, 16.518469f, 64.948967f}, // way0
            //    { -1.221653f, 16.518469f, 64.948967f}, // way1
            //    { 63.545900f, 16.518469f, 61.459461f}, // way2
            //    { 63.545900f, 16.518469f, -1.260376f}, // way3
            //    { 63.545900f, 16.518469f, -63.176165f}, // way4
            //    { -2.752903f, 16.518469f, -63.176165f}, // way5
            //    {-63.425262f, 16.518469f, -63.176165f}, // way6
            //    {-63.425262f, 16.518469f,  0.000000f}  // way7
            //};

            //for (size_t i = 0; i < num_waypoints; ++i) 
            //{
            //    tasy::entity waypoint = engine.create_entity_with_transform();

            //    auto& pos_waypoint = engine.find_component<tasy::position>(waypoint);
            //    pos_waypoint.pos = way_pos[i];

            //    way_points.push_back({waypoint, way_pos[i]});
            //}

            //// debug
            //for (size_t i = 0; i < way_points.size(); ++i)
            //{
            //    std::cout << "way" << i << ": entity=" << way_points[i].first << ", pos=" << way_points[i].second << std::endl;
            //}

            tasy::debugbreak_fail_message("Falta convertir esto a un Lua");
        }

        inline void create_finish_line() 
        {
            //tasy::engine& engine = tasy::engine::get_engine();

            //// STATIC finish line
            //tasy::entity finish_line = engine.create_entity_with_transform();
            //engine.add_component<tasy::rigidbody_static>(finish_line);
            //tasy::sensor_box sb = tasy::make_sensor_box_default();
            //sb.half_extends = tasy::vec3_f32{ 62.0f, 62.0f, 3.0f };
            //engine.add_component<tasy::sensor_box>(finish_line, sb);

            //// Set a position for the finish_line
            //auto& pos_finish_line = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, finish_line);
            //pos_finish_line.pos = { -62.0f, 14.0f, 32.0f };

            std::cout << "---END finish_line---" << std::endl;
            tasy::debugbreak_fail_message("Falta crear esto desde un lua.");
        }

        ////Para calcular el progreso de cada avion de cara al ranking
        //float calculate_progress(tasy::entity e, const std::vector<tasy::vec3_f32>& lap_points, int current_point, int lap, tasy::vec3_f32 position)
        //{
        //    int numPoints = lap_points.size();

        //    // Lap_points actual y siguiente
        //    tasy::vec3_f32 lpA = lap_points[current_point];
        //    tasy::vec3_f32 lpB = lap_points[(current_point + 1) % numPoints];

        //    // Segmento del circuito
        //    tasy::vec3_f32 segment = lpB - lpA;
        //    tasy::vec3_f32 toPlayer = position - lpA;

        //    // Proyeccion de cuanto has avanzado en el tramo - LO DE LOS VECTORES ES UNA MIERDA...
        //    float t = dot(toPlayer, segment) / dot(segment, segment);

        //    // Clamp para evitar valores raros
        //    t = std::clamp(t, 0.0f, 1.0f);

        //    // Progreso total
        //    float progress = lap * numPoints + current_point + t;

        //    return progress;
        //}

        //void update_ranking(std::vector<tasy::entity>& raceEntities, std::unordered_map<tasy::entity, int>& ranking, const std::vector<tasy::vec3_f32>& lap_points)
        //{
        //    //RaceData deberia un struct con la info de la entidad y su progreso
        //    std::vector<RaceData> racers;

        //    // Calcular progreso de cada avion
        //    for (auto e : raceEntities)
        //    {
        //        auto& pos = engine->find_component<tasy::position>(e);

        //        float progress = calculate_progress(
        //            e,
        //            lap_points,
        //            current_point,
        //            lap,
        //            pos.pos
        //        );

        //        racers.push_back({ e, progress });
        //    }

        //    // Ordenar por progreso. Mayor = primero
        //    std::sort(racers.begin(), racers.end(), [](const RaceData& a, const RaceData& b)
        //    {
        //        return a.progress > b.progress; 
        //    });

        //    // Asignar posiciones
        //    for (int i = 0; i < racers.size(); ++i)
        //    {
        //        ranking[racers[i].e] = i + 1;
        //    }
        //}

        /// <summary>
        /// ACCELERATION ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace acceleration
        {
            inline void update_input()
            {
                tasy::engine& engine = tasy::engine::get_engine();

                auto& acc = engine.find_component<tasy::acceleration>(player);
                //auto& vel = engine.find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                auto& ori = engine.find_component<tasy::orientation>(player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));


                if (engine.get_key(tasy::input::Key::W)) {
                    acc.angular_body.x() = rot_acc;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    acc.angular_body.x() = -rot_acc;
                }

                if (engine.get_key(tasy::input::Key::A)) {
                    acc.angular_body.z() = -rot_acc;
                }
                if (engine.get_key(tasy::input::Key::D)) {
                    acc.angular_body.z() = rot_acc;
                }
                if (engine.get_key(tasy::input::Key::Space)) {
                    acc.linear += forward * linear_acc;
                    //std::cout << "acc ? " << acc.linear << std::endl;
                }

                if (engine.get_key(tasy::input::Left)) {
                    acc.angular_world.y() = -rot_acc;
                }
                if (engine.get_key(tasy::input::Right)) {
                    acc.angular_world.y() = rot_acc;
                }

            }

        }
    }
}
