#pragma once

#include <vector>
#include <hamilton/tasy_vec.hpp>

namespace sky {

    class plane_movement_system {
    public:
        plane_movement_system() = default;
        ~plane_movement_system() = default;

        void init();
        void update(float delta_time);
        void fixed_update(float fixed_delta_time);

    private:
        /// <summary>
        /// Updates player movement considering input entry
        /// </summary>
        void update_player(float fixed_delta_time);

        /// <summary>
        /// Updates npcs movement considering way points
        /// </summary>
        void update_enemy_ai_for_kinematic(float fixed_delta_time);

        inline static float enemy_speed = 15.0f;
        //WAY POINTS FOR AI 
        std::vector<tasy::vec3_f32> way_points;

    };

}