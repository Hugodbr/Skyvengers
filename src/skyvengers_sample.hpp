#include <hamilton/tasy_spatial.hpp>
#include <tasy_engine.hpp>

#include <iostream>

namespace sky
{
    tasy::entity player;
    tasy::entity floor;

    namespace kinematic
    {
        // GLOBALS FOR KIN
        float speed_kin = 20.0f; // m/s
        float rot_speed_kin = 15.0f; // m/s
        float linear_damping_coef = 0.1f; // 0 => 100% damping
        float angular_damping_coef = 0.1f;
        float final_height = 1.0f; // meters // the height I want the model to have 

        float speed_kin_vel = 1.0f; // m/s
        float rot_speed_kin_vel = 2.0f; // m/s


        inline void init()
        {
            /*
            engine.load_level("assets/demo.lua");

            bool passed = false;
            for (auto [id, rb] : engine.iter_leading<tasy::rigidbody_kinematic>(tasy::ecs::RB_KINEMATIC_CMP_ID)) {
                tasy::debugbreak_fail_if(passed, "Should only be one camera at this point");
                passed = true;
                player = id;
            }
            passed = false;
            for (auto [id, rb] : engine.iter_leading<tasy::rigidbody_static>(tasy::ecs::RB_STATIC_CMP_ID)) {
                tasy::debugbreak_fail_if(passed, "Should only be one rb static at this point");
                passed = true;
                floor = id;
            }
            /*/
            // ===========================================================================================
            // PLAYER
            // ===========================================================================================
            player = engine.create_entity_with_transform();
            //auto& render_player = engine.find_component<tasy::rendering_entity>(tasy::ecs::RENDERING_ENTITY_CMP_ID, player);
            //engine.toggle_rendering_entity_visibility(player);
            engine.add_component<tasy::rendering_entity>(player, "assets/3D/plane.mesh");
            auto aabb_player = engine.get_AABB_size(player);
            std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, player);
            std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            std::cout << "scale / float player: " << scale_player.scale << std::endl;
            std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;

            // Set rb parameters
            tasy::rigidbody_kinematic rb_kinematic = tasy::make_rigidbody_kinematic_default();
            rb_kinematic.linear_damping_coef = linear_damping_coef;
            rb_kinematic.angular_damping_coef = angular_damping_coef;
            engine.add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);

            // Collider box created without passing parameters creates box of AABB size * SCALE => current box size
            engine.add_component<tasy::collider_box>(player);
            auto& coll_box_player = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, player);
            std::cout << "player collider half: " << coll_box_player.half_extends << std::endl;
            std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

            // Set a position for the player
            auto& pos_player = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, player);
            pos_player.pos = { -60.0f, 20.0f, 0.0f };

            //add a particle generator to player
            tasy::particle_generator pgdata = { tasy::particle_generator::et_point, tasy::particle_generator::PT_STAR, true, 1000 };
            pgdata.particles_per_second = 100;
            pgdata.emision_direction = { 0,0,1 };
            pgdata.active = true;
            pgdata.angle = 20.0f;
            pgdata.force_for_particles_per_second = { 0,0,0 };
            pgdata.particle_size = { 0.1f,0.1f };
            pgdata.particle_max_initial_size = 3;
            pgdata.particle_min_initial_size = 0.5f;
            pgdata.particle_generates_with_random_rotation = true;
            pgdata.start_spectrum_initial_color = { 0.5f,0,0,1 };
            pgdata.end_spectrum_initial_color = { 1.0f,0,0,1 };
            pgdata.time_to_live = 2;
            pgdata.particles_initial_velocity = 10.0f;

            engine.add_component<tasy::particle_generator>(player, pgdata);


            std::cout << "---END PLAYER---" << std::endl;
            // ===========================================================================================
            // ENVIROMENT 
            // ===========================================================================================
            //            // STATIC FLOOR
            //floor = engine.create_entity_with_transform();
            //engine.add_component<tasy::rendering_entity>(floor, "cube.mesh");
            //auto& scale_floor = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, floor);
            //auto aabb_floor = engine.get_AABB_size(floor);
            //std::cout << "aabb floor original: " << aabb_floor << std::endl;
            //scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            //std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            //// Since a box has no defined proportions, we can put scale values directly:
            //scale_floor.scale *= tasy::vec3_f32{ 100.0f, 1.0f, 100.0f };
            //std::cout << "floor current size: " << scale_floor.scale * aabb_floor << std::endl;
            //engine.add_component<tasy::rigidbody_static>(floor);
            //engine.add_component<tasy::collider_box>(floor);
            //auto& coll_box_floor = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, floor);
            //std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            //std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            //// Set a position for the floor
            //auto& pos_floor = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, floor);
            //pos_floor.pos.y() = -0.5f;

            //std::cout << "---END FLOOR---" << std::endl;
            //*/
        }

        inline void fixed_update() {
            // Gravity
            //auto& acc_player = engine.find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
            //acc_player.linear += { 0.0f, -9.8f, 0.0f };

            auto& ori = engine.find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
            //auto& vel = engine.find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
            auto& acc = engine.find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);

            tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
            acc.linear += -forward * 12.0f;
            //std::cout << "acc ? " << acc.linear << std::endl;

        }

        inline void create_map() 
        {
            // ===========================================================================================
            // ENVIROMENT 
            // ===========================================================================================
            // STATIC FLOOR
            floor = engine.create_entity_with_transform();
            engine.add_component<tasy::rendering_entity>(floor, "cube.mesh");
            auto& scale_floor = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, floor);
            auto aabb_floor = engine.get_AABB_size(floor);
            std::cout << "aabb floor original: " << aabb_floor << std::endl;
            scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 193.0f, 3.0f, 193.0f };
            std::cout << "floor current size: " << scale_floor.scale * aabb_floor << std::endl;
            engine.add_component<tasy::rigidbody_static>(floor);
            engine.add_component<tasy::collider_box>(floor);
            auto& coll_box_floor = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, floor);
            std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            // Set a position for the floor
            auto& pos_floor = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, floor);
            pos_floor.pos = { 0.0f, -8.5f, 0.0f };

            std::cout << "---END FLOOR---" << std::endl;

            // STATIC CENTER
            tasy::entity center = engine.create_entity_with_transform();
            engine.add_component<tasy::rendering_entity>(center, "cube.mesh");
            auto& scale_center = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, center);
            auto aabb_center = engine.get_AABB_size(center);
            std::cout << "aabb center original: " << aabb_center << std::endl;
            scale_center.scale /= aabb_center.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "center: scale / float: = " << scale_center.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_center.scale *= tasy::vec3_f32{ 73.0f, 44.5f, 104.0f };
            std::cout << "center current size: " << scale_center.scale * aabb_center << std::endl;
            engine.add_component<tasy::rigidbody_static>(center);
            engine.add_component<tasy::collider_box>(center);
            auto& coll_box_center = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, center);
            std::cout << "center static collider half: " << coll_box_center.half_extends << std::endl;
            std::cout << "center static collider2x: " << coll_box_center.half_extends * 2 << std::endl;

            // Set a position for the center
            auto& pos_center = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, center);
            pos_center.pos = { 0.0f, 16.0f, 0.0f };

            std::cout << "---END center---" << std::endl;

            // STATIC WALLS 1
            tasy::entity wall1 = engine.create_entity_with_transform();
            engine.add_component<tasy::rendering_entity>(wall1, "cube.mesh");
            auto& scale_wall1 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall1);
            auto aabb_wall1 = engine.get_AABB_size(wall1);
            std::cout << "aabb wall1 original: " << aabb_wall1 << std::endl;
            scale_wall1.scale /= aabb_wall1.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "wall1: scale / float: = " << scale_wall1.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_wall1.scale *= tasy::vec3_f32{ 9.0f, 44.5f, 194.0f };
            std::cout << "wall1 current size: " << scale_wall1.scale * aabb_wall1 << std::endl;
            engine.add_component<tasy::rigidbody_static>(wall1);
            engine.add_component<tasy::collider_box>(wall1);
            auto& coll_box_wall1 = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, wall1);
            std::cout << "wall1 static collider half: " << coll_box_wall1.half_extends << std::endl;
            std::cout << "wall1 static collider2x: " << coll_box_wall1.half_extends * 2 << std::endl;

            // Set a position for the wall1
            auto& pos_wall1 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall1);
            pos_wall1.pos = { 91.0f, 16.0f, 0.0f };

            std::cout << "---END wall1---" << std::endl;

            // STATIC WALLS 2
            tasy::entity wall2 = engine.create_entity_with_transform();
            engine.add_component<tasy::rendering_entity>(wall2, "cube.mesh");
            auto& scale_wall2 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall2);
            auto aabb_wall2 = engine.get_AABB_size(wall2);
            std::cout << "aabb wall2 original: " << aabb_wall2 << std::endl;
            scale_wall2.scale /= aabb_wall2.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "wall2: scale / float: = " << scale_wall2.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_wall2.scale *= tasy::vec3_f32{ 9.0f, 44.5f, 194.0f };
            std::cout << "wall2 current size: " << scale_wall2.scale * aabb_wall2 << std::endl;
            engine.add_component<tasy::rigidbody_static>(wall2);
            engine.add_component<tasy::collider_box>(wall2);
            auto& coll_box_wall2 = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, wall2);
            std::cout << "wall2 static collider half: " << coll_box_wall2.half_extends << std::endl;
            std::cout << "wall2 static collider2x: " << coll_box_wall2.half_extends * 2 << std::endl;

            // Set a position for the wall2
            auto& pos_wall2 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall2);
            pos_wall2.pos = { -91.0f, 16.0f, 0.0f };

            std::cout << "---END wall2---" << std::endl;

            // STATIC WALLS 3
            tasy::entity wall3 = engine.create_entity_with_transform();
            engine.add_component<tasy::rendering_entity>(wall3, "cube.mesh");
            auto& scale_wall3 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall3);
            auto aabb_wall3 = engine.get_AABB_size(wall3);
            std::cout << "aabb wall3 original: " << aabb_wall3 << std::endl;
            scale_wall3.scale /= aabb_wall3.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "wall3: scale / float: = " << scale_wall3.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_wall3.scale *= tasy::vec3_f32{ 194.0f, 44.5f, 9.0f };
            std::cout << "wall3 current size: " << scale_wall3.scale * aabb_wall3 << std::endl;
            engine.add_component<tasy::rigidbody_static>(wall3);
            engine.add_component<tasy::collider_box>(wall3);
            auto& coll_box_wall3 = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, wall3);
            std::cout << "wall3 static collider half: " << coll_box_wall3.half_extends << std::endl;
            std::cout << "wall3 static collider2x: " << coll_box_wall3.half_extends * 2 << std::endl;

            // Set a position for the wall3
            auto& pos_wall3 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall3);
            pos_wall3.pos = { 0.0f, 16.0f, -91.0f };

            std::cout << "---END wall3---" << std::endl;

            // STATIC WALLS 4
            tasy::entity wall4 = engine.create_entity_with_transform();
            engine.add_component<tasy::rendering_entity>(wall4, "cube.mesh");
            auto& scale_wall4 = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, wall4);
            auto aabb_wall4 = engine.get_AABB_size(wall4);
            std::cout << "aabb wall4 original: " << aabb_wall4 << std::endl;
            scale_wall4.scale /= aabb_wall4.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "wall4: scale / float: = " << scale_wall4.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_wall4.scale *= tasy::vec3_f32{ 194.0f, 44.5f, 9.0f };
            std::cout << "wall4 current size: " << scale_wall4.scale * aabb_wall4 << std::endl;
            engine.add_component<tasy::rigidbody_static>(wall4);
            engine.add_component<tasy::collider_box>(wall4);
            auto& coll_box_wall4 = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, wall4);
            std::cout << "wall4 static collider half: " << coll_box_wall4.half_extends << std::endl;
            std::cout << "wall4 static collider2x: " << coll_box_wall4.half_extends * 2 << std::endl;

            // Set a position for the wall4
            auto& pos_wall4 = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, wall4);
            pos_wall4.pos = { 0.0f, 16.0f, 91.0f };

            std::cout << "---END wall4---" << std::endl;

            // STATIC CEIL
            tasy::entity ceil = engine.create_entity_with_transform();
            engine.add_component<tasy::rendering_entity>(ceil, "cube.mesh");
            auto& scale_ceil = engine.find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, ceil);
            auto aabb_ceil = engine.get_AABB_size(ceil);
            std::cout << "aabb ceil original: " << aabb_ceil << std::endl;
            scale_ceil.scale /= aabb_ceil.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "ceil: scale / float: = " << scale_ceil.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_ceil.scale *= tasy::vec3_f32{ 193.0f, 3.0f, 193.0f };
            std::cout << "ceil current size: " << scale_ceil.scale * aabb_ceil << std::endl;
            engine.add_component<tasy::rigidbody_static>(ceil);
            engine.add_component<tasy::collider_box>(ceil);
            auto& coll_box_ceil = engine.find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, ceil);
            std::cout << "ceil static collider half: " << coll_box_ceil.half_extends << std::endl;
            std::cout << "ceil static collider2x: " << coll_box_ceil.half_extends * 2 << std::endl;

            // Set a position for the ceil
            auto& pos_ceil = engine.find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ceil);
            pos_ceil.pos = { 0.0f, 36.0f, 0.0f };

            std::cout << "---END ceil---" << std::endl;
        }

        /// <summary>
        /// ACCELERATION ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace acceleration
        {
            inline void update_input()
            {
                auto& acc = engine.find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                //auto& vel = engine.find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                auto& ori = engine.find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));


                if (engine.get_key(tasy::input::Key::W)) {
                    acc.angular_body.x() = -rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    acc.angular_body.x() = rot_speed_kin;
                }

                if (engine.get_key(tasy::input::Key::A)) {
                    acc.angular_body.z() = rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Key::D)) {
                    acc.angular_body.z() = -rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Key::Space)) {
                    acc.linear += -forward * 3.0f * speed_kin;
                    //std::cout << "acc ? " << acc.linear << std::endl;
                }

                if (engine.get_key(tasy::input::Left)) {
                    acc.angular_world.y() = rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Right)) {
                    acc.angular_world.y() = -rot_speed_kin;
                }

            }

        }
    }
}
