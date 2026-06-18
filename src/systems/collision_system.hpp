#pragma once

namespace sky 
{
    class collision_system 
    {
    public:
        collision_system();
        ~collision_system() = default;
    
        bool race_finished = false;

        void init();
        void update(float delta_time);
        void fixed_update(float fixed_delta_time);
    };

}