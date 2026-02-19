#include <tasy_rendering_backend_ogre.hpp>

int main(){
    tasy::rendering_backend_ogre og = tasy::rendering_backend_ogre{};
    og.init_ogre();
    auto scene1 = og.push_back_scene();
    auto cam_node = og.create_node(scene1);
    og.create_camera(cam_node, scene1);
    auto light_node = og.create_node(scene1);
    og.create_light(light_node, scene1);
    while(og.update());
    og.end_ogre();
}