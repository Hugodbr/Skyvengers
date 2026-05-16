#pragma once
#include <hamilton/tasy_vec.hpp>
#include <vector>

namespace sky {

    class lap_system {

        private:
            float calculate_progress(int current_point, int lap, tasy::vec3_f32 position);
            void update_ranking();
            //Vector de waypoints
            std::vector<tasy::vec3_f32> way_points;
            float trigger_radius = 30.0f;
        public:
            lap_system() = default;
            ~lap_system() = default;

            void init();
            void exit();
            void update(float delta_time);
            void fixed_update(float fixed_delta_time);
    };

}