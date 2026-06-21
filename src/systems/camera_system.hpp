#pragma once

#include <tasy_entity.hpp>

namespace sky {

    class camera_system {

    public:
        camera_system() = default;
        ~camera_system() = default;

        void init();
        void update(float delta_time);
        void fixed_update(float fixed_delta_time);

    private:
        /// <summary>
        /// Creates camera using Lua prefab. Assigns main camera
        /// </summary>
        void create_camera();

        /// <summary>
        /// Updates camera position to third person position
        /// </summary>
        void update_third_person_camera();

    };

}