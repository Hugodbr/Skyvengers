#pragma once

#include <vector>
#include <tasy_identifier_allocator.hpp>
#include <Ogre.h>

namespace tasy{
struct ogre_node_storage{
    using allocator_id_type = int;
    std::vector<std::vector<Ogre::SceneNode*>> scene_nodes_per_scene{};
    std::vector<identifier_allocator<allocator_id_type>> id_allocator_per_scene{};
    void pop_back_scene(){
        scene_nodes_per_scene.pop_back();
        id_allocator_per_scene.pop_back();
    }
    void push_back_scene(){
        scene_nodes_per_scene.emplace_back();
        id_allocator_per_scene.emplace_back();
    }
    void update_scene_count(int n){
        while(n < scene_nodes_per_scene.size()){
            pop_back_scene();
        }
        while(n > scene_nodes_per_scene.size()){
            push_back_scene();
        }
    }
    /**
     * Returns the position in which the ogre scene node was stored.
     * That position is relative to its scene
     */
    allocator_id_type insert_scene_node(Ogre::SceneNode* s, const allocator_id_type scene_number){
        std::vector<Ogre::SceneNode*>& v = scene_nodes_per_scene.at(scene_number);
        allocator_id_type position_for_new_scene_node = id_allocator_per_scene.at(scene_number).allocate();
        if(position_for_new_scene_node==v.size())
            v.push_back(s);
        else{
            Ogre::SceneNode*& ogre_node = v.at(position_for_new_scene_node);
            if(ogre_node!=nullptr){
                assert(false && "Error: inserting Ogre::SceneNode* at non nullptr location in call to tasy::insert_scene_node in tasy_ogre_node_storage line 40");
                exit(EXIT_FAILURE);
            }
            ogre_node = s;
        }
        return position_for_new_scene_node;
    }
    /**
     * Erases an scene node of a given scene by scene_node_id
     * This function will throw an error if there was no valid scene_node at that location
     */
    void erase_scene_node(const allocator_id_type scene_node_id, const allocator_id_type scene_number){
        std::vector<Ogre::SceneNode*>& v = scene_nodes_per_scene.at(scene_number);
        Ogre::SceneNode*& ogre_node = v.at(scene_node_id);
        if(ogre_node==nullptr){
            assert(false && "Error: erasing non existing scene node at scene_node_id location in call to tasy::erase_scene_node in tasy_ogre_node_storage line 50");
            exit(EXIT_FAILURE);
        }
        id_allocator_per_scene.at(scene_number).free(scene_node_id);
        ogre_node = nullptr;
    }
};
}