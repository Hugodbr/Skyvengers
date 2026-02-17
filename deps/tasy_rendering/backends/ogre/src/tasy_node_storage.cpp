#include "tasy_node_storage.hpp"

namespace tasy{
    void node_storage::pop_back_scene(){
        scene_nodes_per_scene.pop_back();
        id_allocator_per_scene.pop_back();
    }
    void node_storage::push_back_scene(){
        scene_nodes_per_scene.emplace_back();
        id_allocator_per_scene.emplace_back();
    }
    void node_storage::update_scene_count(std::size_t n){
        while(n < scene_nodes_per_scene.size()){
            pop_back_scene();
        }
        while(n > scene_nodes_per_scene.size()){
            push_back_scene();
        }
    }
    node_id_t node_storage::insert_scene_node(Ogre::SceneNode* s, const scene_id_t scene_id){
        const auto scene_index = scene_id.read_index();
        std::vector<Ogre::SceneNode*>& v = scene_nodes_per_scene.at(scene_index);
        node_id_t position_for_new_scene_node = id_allocator_per_scene.at(scene_index).allocate();
        const auto position_index = position_for_new_scene_node.read_index();
        if(position_index == v.size())
            v.push_back(s);
        else{
            Ogre::SceneNode*& ogre_node = v.at(position_index);
            if(ogre_node!=nullptr){
                assert(false && "Error: inserting Ogre::SceneNode* at non nullptr location in call to tasy::insert_scene_node in tasy_ogre_node_storage line 40");
                exit(EXIT_FAILURE);
            }
            ogre_node = s;
        }
        return position_for_new_scene_node;
    }
    void node_storage::erase_scene_node(const node_id_t scene_node_id, const scene_id_t scene_id){
        const auto scene_index = scene_id.read_index();
        std::vector<Ogre::SceneNode*>& v = scene_nodes_per_scene.at(scene_index);
        Ogre::SceneNode*& ogre_node = v.at(scene_node_id.read_index());
        if(ogre_node==nullptr){
            assert(false && "Error: erasing non existing scene node at scene_node_id location in call to tasy::erase_scene_node in tasy_ogre_node_storage line 50");
            exit(EXIT_FAILURE);
        }
        id_allocator_per_scene.at(scene_index).free(scene_node_id);
        ogre_node = nullptr;
    }
    Ogre::SceneNode* node_storage::get_ogre_node(const node_id_t node_id, const scene_id_t scene_id){
        Ogre::SceneNode* ogre_node = scene_nodes_per_scene.at(scene_id.read_index()).at(node_id.read_index());
        if(ogre_node==nullptr){
            assert(false && "The node node_storage::get_ogre_node is searching for has previously been destroyed");
            exit(EXIT_FAILURE);
        }
        return ogre_node;
    }
}