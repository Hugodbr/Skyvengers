local level = {}

-- -- Light & Camera
-- table.insert(level,
-- {
--     components = {
--         light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 1000, LightTypes.point),
--         --light = Light.new(0, Vec3.MakeVec3(1.0, 1.0, 1.0), 1000.0),
--         position = Position.new(Vec3.MakeVec3(0.0, 50.0, 0.0)),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         scale = Scale.new(Vec3.MakeVec3(1.0, 1.0, 1.0)),
--         camera_descriptor = CameraDescriptor.new(90, 0.1, 10000.0),
--         tag_camera = TagCamera.new()
--     }
-- })

-- Menu Background
table.insert(level,
{
    components = {
        image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
            "assets/img/SNOPI.jpg",
            Rect.MakeRectCorner(
                Vec2.MakeVec2(0,0),
                Vec2.MakeVec2(1,1)
            ),
            PanelAuto.new(true)
        )
    }
})


-- Tocar si quereis
local button_height = 0.08;
local button_proportion = 140.0/60.0;
local buttons_size = Vec2.MakeVec2(button_proportion * button_height, button_height);
local but_start_y = 0.85;
local but_separation = 0.1;
-- NO tocar
local half_button_x_size = buttons_size.x/2;
but_separation = but_separation/2;
local x_but_delta = half_button_x_size+but_separation;
table.insert(level,
{
    components = {
        image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
            "assets/img/SNOPI.jpg",
            Rect.MakeRectCentered(
                Vec2.MakeVec2(0.5-x_but_delta,but_start_y),
                buttons_size
            ),
            PanelAuto.new(true)
        ),
        button = Button.MakeButton("assets/img/start_idle.png","assets/img/start_hover.png","assets/img/start_pressed.png"),
        ui_menu_start_button = UIMenuStartButton.new()
    }
})
table.insert(level,
{
    components = {
        image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
            "assets/img/SNOPI.jpg",
            Rect.MakeRectCentered(
                Vec2.MakeVec2(0.5+x_but_delta,but_start_y),
                buttons_size
            ),
            PanelAuto.new(true)
        ),
        button = Button.MakeButton("assets/img/exit_idle.png","assets/img/exit_hover.png","assets/img/exit_pressed.png"),
        ui_menu_exit_button = UIMenuExitButton.new()
    }
})

return level