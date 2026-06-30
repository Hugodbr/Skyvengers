#include "camera_system.hpp"

#include <tasy_engine.hpp>
#include <tasy_entity.hpp>
#include <tasy_game_api.hpp> 
#include <hamilton/tasy_spatial.hpp>

#include "components/game_components.hpp"

namespace sky {

    void camera_system::init()
    {
        create_camera();
    }

    void camera_system::update(float delta_time)
    {
        (void)delta_time;
    }

    void camera_system::fixed_update(float fixed_delta_time)
    {
        (void)fixed_delta_time;
        update_third_person_camera();
    }

    void camera_system::create_camera()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto cam_view = engine.iter_leading<tasy::camera>();
        if (cam_view.begin() == cam_view.end()) {
            tasy::log("[camera_system::create_camera] NO CAMERA FOUND.");
            engine.demand_exit();
            return;
        }
    }

    void camera_system::update_third_person_camera()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        auto cam_view = engine.iter_leading<tasy::camera, tasy::position&>();
        if (cam_view.begin() == cam_view.end()) {
            tasy::log("[camera_system::update_third_person_camera] NO CAMERA FOUND.");
            engine.demand_exit();
            return;
        }
        auto [camera, cam_cmp, cam_pos_cmp] = *cam_view.begin();

        auto player_view = engine.iter_leading<sky::player_tag, tasy::position&, tasy::orientation&>();
        if (player_view.begin() == player_view.end()) {
            tasy::log("[camera_system::update_third_person_camera] NO PLAYER FOUND.");
            engine.demand_exit();
            return;
        }
        auto [player, player_tag, player_pos_cmp, player_ori_cmp] = *player_view.begin();

        // Player position
        tasy::vec3_f32 player_pos = player_pos_cmp.pos;

        // Forward of camera = plane orientation
        tasy::versor_f32 q = tasy::versor_f32::from(player_ori_cmp.ori);
        tasy::vec3_f32 forward = tasy::versor_rotate(q, { 0, 0, -1 });

        // Camera parameters
        float distance = 10.0f;
        float height = 5.0f;

        // Camera Position, behind and up
        tasy::vec3_f32 cam_pos =
            player_pos                       //X
            + tasy::vec3_f32{ 0, height, 0 } //Y
        + forward * distance;                //Z

        // Apply Camera Position
        cam_pos_cmp.pos = cam_pos;

        // Look at player
        engine.look_towards_point(
            camera,
            player_pos,
            tasy::vec3_f32{ 0, 1, 0 }
        );
    }
}
