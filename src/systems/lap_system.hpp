#pragma once
#include <hamilton/tasy_vec.hpp>


namespace sky {

    class lap_system {

        private:
            float calculate_progress(int current_point, int lap, tasy::vec3_f32 position);
            void update_ranking();

        public:
            lap_system() = default;
            ~lap_system() = default;

            void init();
            void update(float delta_time);
            void fixed_update(float fixed_delta_time);
    };

}