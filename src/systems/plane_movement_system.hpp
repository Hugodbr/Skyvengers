#pragma once

namespace sky {

    class plane_movement_system {

        private:
            void update_player(float fixed_delta_time);
            void update_enemy_ai(float fixed_delta_time);

        public:
            plane_movement_system() = default;
            ~plane_movement_system() = default;

            void init();
            void update(float delta_time);
            void fixed_update(float fixed_delta_time);
    };

}