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

return level