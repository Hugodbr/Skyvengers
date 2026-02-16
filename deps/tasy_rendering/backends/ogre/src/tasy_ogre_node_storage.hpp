#pragma once

#include <vector>
#include <tasy_identifier_allocator.hpp>
#include <Ogre.h>

namespace tasy{
struct ogre_node_storage{
    typedef int allocator_id_t;
    std::vector<std::vector<Ogre::SceneNode*>> scene_nodes_per_scene{};
    std::vector<identifier_allocator<allocator_id_t>> id_allocator_per_scene{};
    /**
     * Does not erase the scene, it only eliminates the scene_node pointers of all the elements of that scene 
     */
    void pop_back_scene();
    /**
     * Does not create the scene, it only allows to save elements of that scene into this structure 
     */
    void push_back_scene();
    /**
     * Uses pop_back_scene and push_back_scene until the number of scenes is equal to n
     */
    void update_scene_count(int n);
    /**
     * Returns the position in which the ogre scene node was stored.
     * That position is relative to its scene
     */
    allocator_id_t insert_scene_node(Ogre::SceneNode* s, const allocator_id_t scene_number);
    /**
     * Erases an scene node of a given scene by scene_node_id
     * This function will throw an error if there was no valid scene_node at that location
     */
    void erase_scene_node(const allocator_id_t scene_node_id, const allocator_id_t scene_number);
};
}