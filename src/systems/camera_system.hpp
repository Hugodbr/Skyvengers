#pragma once
#include <tasy_entity.hpp>

namespace sky {

    class camera_system {

        private:
            void create_camera();
            void update_third_person_camera();
            tasy::entity camera_ent;

        public:
            camera_system() = default;
            ~camera_system() = default;

            void init();
            void update(float delta_time);
            void fixed_update(float fixed_delta_time);
    };

}