#include "tasy_ogre_node_storage.hpp"

namespace tasy{
    void ogre_node_storage::pop_back_scene(){
        scene_nodes_per_scene.pop_back();
        id_allocator_per_scene.pop_back();
    }
    void ogre_node_storage::push_back_scene(){
        scene_nodes_per_scene.emplace_back();
        id_allocator_per_scene.emplace_back();
    }
    void ogre_node_storage::update_scene_count(int n){
        while(n < scene_nodes_per_scene.size()){
            pop_back_scene();
        }
        while(n > scene_nodes_per_scene.size()){
            push_back_scene();
        }
    }
    ogre_node_storage::allocator_id_t ogre_node_storage::insert_scene_node(Ogre::SceneNode* s, const ogre_node_storage::allocator_id_t scene_number){
        std::vector<Ogre::SceneNode*>& v = scene_nodes_per_scene.at(scene_number);
        allocator_id_t position_for_new_scene_node = id_allocator_per_scene.at(scene_number).allocate();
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
    void ogre_node_storage::erase_scene_node(const allocator_id_t scene_node_id, const allocator_id_t scene_number){
        std::vector<Ogre::SceneNode*>& v = scene_nodes_per_scene.at(scene_number);
        Ogre::SceneNode*& ogre_node = v.at(scene_node_id);
        if(ogre_node==nullptr){
            assert(false && "Error: erasing non existing scene node at scene_node_id location in call to tasy::erase_scene_node in tasy_ogre_node_storage line 50");
            exit(EXIT_FAILURE);
        }
        id_allocator_per_scene.at(scene_number).free(scene_node_id);
        ogre_node = nullptr;
    }
}