#pragma once

#include <hamilton/tasy_spatial.hpp>
#include <tasy_engine.hpp>

namespace sky {

    class move_all_system {

        private:
        tasy::vec3_f32 init_pos;
        tasy::vec3_f32 recorded_pos;
        tasy::vec3_f32 recorded_scale;

        tasy::entity savior_entity;

        tasy::vec3_f32 init_half_size;
        //tasy::vec3_f32 recorded_pos;

        //Move speed
        float ms = 34.0f;

        public:
            move_all_system() = default;
            ~move_all_system() = default;

            void init();
            void update(float delta_time);
            void fixed_update(float fixed_delta_time);

            void record_and_print();
            void print_delta_recorded();
            void print_current();
    };

}