#include "tasy_rendering_backend_ogre.hpp"
#include <tasy_error.hpp>

namespace tasy{
        scene_id_t rendering_backend_ogre::push_back_scene(){
            //CREATE SCENE IN OGRE
            //push back scene to scene_storage
            //TODO: create scene and add it to scene_storage
            node_storage.push_back_scene();

            tasy::unimplemented_fail("Error: unimplemented function rendering_backend_ogre::push_back_scene");
            return scene_id_t{};
        }
        void rendering_backend_ogre::pop_back_scene(){
            //ERASE SCENE IN OGRE
            Ogre::SceneManager* ogre_scene = scene_storage.at(scene_storage.size()-1);
            (void)ogre_scene;
            //TODO: ITERATE OVER ALL OBJECTS IN THIS SCENE detach from node, and then delete
            //ogre_scene->destroyAllParticleSystems();ogre_scene->destroyAllEntities();ogre_scene->destroyAllCameras();
            scene_storage.pop_back();
            node_storage.pop_back_scene();
        }
        node_id_t rendering_backend_ogre::create_node(scene_id_t scene_id){
            //CREATE NODE IN OGRE SCENE
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::SceneNode* ogre_node = scene_storage.at(scene_index)->getRootSceneNode()->createChildSceneNode();
            return node_storage.insert_scene_node(ogre_node, scene_id);
        }
        node_id_t rendering_backend_ogre::erase_node(node_id_t node_id, scene_id_t scene_id){
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to erase a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::erase_node");
                exit(EXIT_FAILURE);
            }
            scene_storage.at(scene_index)->destroySceneNode(node_storage.get_ogre_node(node_id,scene_id));
            node_storage.erase_scene_node(node_id,scene_id);
        
            tasy::unimplemented_fail("Error: unimplemented function rendering_backend_ogre::erase_node");
            return node_id_t{};
        }
        void rendering_backend_ogre::createEntity(node_id_t node_id, scene_id_t scene_id, std::string mesh_name){
            Ogre::Entity* ogre_entity = scene_storage.at(scene_id.read_index())->createEntity(mesh_name);
            node_storage.get_ogre_node(node_id, scene_id)->attachObject(ogre_entity);
        }
        void rendering_backend_ogre::destroyEntity(node_id_t node_id, scene_id_t scene_id){
            node_storage.get_ogre_node(node_id,scene_id)->destroyAllObjects();
        }
}