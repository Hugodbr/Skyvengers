#ifndef TASY_RENDERING_BACKEND_HPP
#define TASY_RENDERING_BACKEND_HPP
#include "tasy_node_storage.hpp"
#include <Ogre.h>

namespace tasy{
    struct rendering_backend_ogre{
        node_storage node_storage{};
        std::vector<Ogre::SceneManager*> scene_storage{};

        node_id_t createNode(scene_id_t scene_id);
        void eraseNode(scene_id_t scene_id, node_id_t node_id);

        scene_id_t push_back_scene();
        void pop_back_scene();
        node_id_t create_node(scene_id_t scene);
        node_id_t erase_node(node_id_t node_id, scene_id_t scene_id);
        /** Creates an entity with given mesh and attach it to the given Ogre::SceneNode */
        void createEntity(node_id_t node_id, scene_id_t scene_id, std::string mesh_name);
        void destroyEntity(node_id_t node_id, scene_id_t scene_id);
    };
}

#endif