#include <Ogre.h>
#include <OgreRoot.h>
#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <windows.h>

// XXX: source -> https://wiki.ogre3d.org/Ogre+Wiki+Tutorial+Framework#TinyOgre

struct window_procedure_userdata {
    WNDPROC previous_procedure{nullptr};
    bool close_requested{false};
};

LRESULT CALLBACK window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    auto* data =
        reinterpret_cast<window_procedure_userdata*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    if (msg == WM_CLOSE) {
        data->close_requested = true;
        return 0;
    }
    return CallWindowProc(data->previous_procedure, hwnd, msg, wparam, lparam);
}

int main(void) {
    auto root = Ogre::Root("plugins.cfg");
    std::cout << "Ogre Root: " << static_cast<const void*>(&root) << std::endl;


    // set up resources
    // Load resource paths from config file
    Ogre::ConfigFile configuration_file{};
    configuration_file.load("resources.cfg");

    // Go through all sections & settings in the file
    const Ogre::ConfigFile::SettingsBySection_ &grouped_settings = configuration_file.getSettingsBySection();

    for (const auto &settings : grouped_settings) {
        const Ogre::String &section_name = settings.first;
        for (const auto it : settings.second) {
            const Ogre::String &type_name = it.first;
            const Ogre::String &architecture_name = it.second;
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
                architecture_name, type_name, section_name
            );
        }
    }


    // if (!root.restoreConfig()) {
    //     if (!root.showConfigDialog(Ogre::ConfigDialog{})) {
    //         std::println(stderr, "User canceled config dialog. Exiting.");
    //         return 1;
    //     }
    // }
    root.setRenderSystem(root.getAvailableRenderers().front());
    static constexpr auto window_deleter = [](Ogre::RenderWindow* win) {
        win->destroy();
    };
    auto window = std::unique_ptr<Ogre::RenderWindow, decltype(window_deleter)>(
        root.initialise(true),
        window_deleter
    );
    std::cout << "Ogre Render Window: " << static_cast<const void*>(window.get()) << std::endl;


    HWND window_handle = nullptr;
    window->getCustomAttribute("WINDOW", &window_handle);
    window_procedure_userdata data{
        reinterpret_cast<WNDPROC>(GetWindowLongPtr(window_handle, GWLP_WNDPROC)),
        false
    };
    SetWindowLongPtr(window_handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&data));
    SetWindowLongPtr(window_handle, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(window_procedure));


    auto scene_manager_deleter = [&root](Ogre::SceneManager* manager) {
        manager->clearScene();
        root.destroySceneManager(manager);
    };
    auto scene_manager = std::unique_ptr<Ogre::SceneManager, decltype(scene_manager_deleter)>(
        root.createSceneManager(),
        scene_manager_deleter
    );


    static constexpr Ogre::Vector3 node_position{0.0, 0.0, 500.0};
    auto camera_node = scene_manager->getRootSceneNode()->createChildSceneNode();
    auto camera = scene_manager->createCamera("main_camera");
    camera_node->attachObject(camera);
    camera_node->setPosition(Ogre::Vector3{500.0, -500.0, -500.0});
    camera_node->lookAt(node_position, Ogre::Node::TransformSpace::TS_WORLD);

    auto viewport = window->addViewport(camera);

    // auto ogre_scene_node_deleter = [&scene_manager](Ogre::SceneNode *node) {
    //     scene_manager->destroySceneNode(node);
    // };
    auto mesh_node = scene_manager->getRootSceneNode()->createChildSceneNode();
    auto mesh = scene_manager->createEntity("cube.mesh");
    mesh_node->attachObject(mesh);
    mesh_node->translate(node_position);

    auto light_node = scene_manager->getRootSceneNode()->createChildSceneNode();
    auto light = scene_manager->createLight(Ogre::Light::LightTypes::LT_DIRECTIONAL);
    light_node->attachObject(light);

    scene_manager->setAmbientLight(Ogre::ColourValue{0.35f, 0.35f, 0.55f});


    MSG queue_message;
    int queue_message_status;
    bool done = false;
    bool error = false;
    while (!done) {
        root.renderOneFrame();
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
        
        // extern void game_update(Ogre::Root& root);
        // game_update(root);

        queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
        while (queue_message_status > 0) {
            TranslateMessage(&queue_message);
            DispatchMessage(&queue_message);
            queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
        }

        error |= (queue_message_status == -1);
        done = data.close_requested || error;
    }


    if (error) {
        std::cerr << "Error in message loop" << std::endl;
        return 1;
    } else {
        std::cout << "Exiting cleanly" << std::endl;
        return 0;
    }
    // OgreBites::ApplicationContext app_context;
}