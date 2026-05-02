#pragma once

namespace sky 
{
    class collision_system 
    {
    
        private:
    
        public:
            collision_system();
            ~collision_system() = default;
    
            void init();
            void update(float delta_time);
            void fixed_update(float fixed_delta_time);
    };

}