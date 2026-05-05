local level = {}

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

local button_height = 0.40;
local button_proportion = 80.0/100.0;
local buttons_size = Vec2.MakeVec2(button_proportion * button_height, button_height);
local but_start_y = 0.40;
local but_separation = 0.1;
local half_but_x = buttons_size.x/2;
table.insert(level,
{
    components = {
        image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
            "assets/img/SNOPI.jpg",
            Rect.MakeRectCentered(
                Vec2.MakeVec2(0.5-(but_separation+half_but_x),but_start_y),
                buttons_size
            ),
            PanelAuto.new(true)
        ),
        button = Button.MakeButton("assets/img/llpsd_lvl.png","assets/img/llpsd_lvl_hvr.png","assets/img/llpsd_lvl.png"),
    }
})
table.insert(level,
{
    components = {
        image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
            "assets/img/SNOPI.jpg",
            Rect.MakeRectCentered(
                Vec2.MakeVec2(0.5+(but_separation+half_but_x),but_start_y),
                buttons_size
            ),
            PanelAuto.new(true)
        ),
        button = Button.MakeButton("assets/img/cmplx_lvl.png","assets/img/cmplx_lvl_hvr.png","assets/img/cmplx_lvl.png"),
    }
})

button_scale = 0.5;
buttons_size = Vec2.MakeVec2(0.4*button_scale,0.3*button_scale)
table.insert(level,
{
    components = {
        image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
            "assets/img/SNOPI.jpg",
            Rect.MakeRectCentered(
                Vec2.MakeVec2(0.5,0.8),
                buttons_size
            ),
            PanelAuto.new(true)
        ),
        button = Button.MakeButton("assets/img/back_idle.png","assets/img/back_hover.png","assets/img/back_pressed.png"),
    }
})

return level;