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
            "assets/img/SNOPI.png",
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
local but_start_y = 0.91;
local but_separation = 0.15;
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
    }
})

-- TEXTO POSICIONES AVIONES

--tocar si quereis
local n_players = 5.0;
local text_proportion = Vec2.MakeVec2(0.3,0.2);
local min_size = 0.25;
local max_size = 1.0;
local min_text_size = 16;
local max_text_size = 56;
local text_start_y_pos = 0.25;
local separation = 0;
local text_x_pos = 0.35;
local x_delta = 0.016;

--no tocar
local rect_size_delta = (max_size-min_size) / (n_players-1.0);
local font_size_delta = (max_text_size-min_text_size) / (n_players-1.0);

local acumulated_y = 0.0;

--text boxes for players names
for i=0,(n_players-1),1 do
    local j = n_players-i;
    local current_rect_size_delta = min_size+(rect_size_delta*j);
    local font_size = math.floor(min_text_size + j * font_size_delta);
    table.insert(level,
    {
        components = {
            uitext_descriptor_rect_panel_bundle = UITextDescriptorRectPanelBundle.MakeUITextDescriptorRectPanelBundle(
                UITextDescriptor.MakeUITextDescriptor(Vec4.MakeVec4(0,0,0,1), font_size, "Player"..tostring(1+i),"assets/font/PS2P.ttf",true),
                Rect.MakeRectCentered(
                    Vec2.MakeVec2(text_x_pos-(x_delta*i),text_start_y_pos+acumulated_y),
                    Vec2.MakeVec2(
                        text_proportion.x*current_rect_size_delta,
                        text_proportion.y*current_rect_size_delta
                    )
                ),
                PanelAuto.new(true)
            ),
        }
    });
    acumulated_y = acumulated_y + ((current_rect_size_delta*text_proportion.y)/2);
end

--only numbers
acumulated_y = 0
text_x_pos = text_x_pos - 0.15;
x_delta = 0.006;

colors = {
    Vec4.MakeVec4(0.8117647058823529,0.7098039215686275,0.2156862745098039,1),--Gold
    Vec4.MakeVec4(0.7529411764705882,0.7529411764705882,0.7529411764705882,1),--silver
    Vec4.MakeVec4(0.80,0.50,0.20,1),--bronze
}
for i=4, (n_players),1 do
    table.insert(colors, Vec4.MakeVec4(1,1,1,1));
end

for i=0,(n_players-1),1 do
    local j = n_players-i;
    local current_rect_size_delta = min_size+(rect_size_delta*j);
    local font_size = math.floor(min_text_size + j * font_size_delta);
    table.insert(level,
    {
        components = {
            uitext_descriptor_rect_panel_bundle = UITextDescriptorRectPanelBundle.MakeUITextDescriptorRectPanelBundle(
                UITextDescriptor.MakeUITextDescriptor(colors[i+1], font_size, tostring(1+i)..".","assets/font/PS2P.ttf",true),
                Rect.MakeRectCentered(
                    Vec2.MakeVec2(text_x_pos-(x_delta*i),text_start_y_pos+acumulated_y),
                    Vec2.MakeVec2(
                        text_proportion.x*current_rect_size_delta,
                        text_proportion.y*current_rect_size_delta
                    )
                ),
                PanelAuto.new(true)
            ),
        }
    });
    acumulated_y = acumulated_y + ((current_rect_size_delta*text_proportion.y)/2);
end


-- YOUR TIME
table.insert(level,{
    components = {
        uitext_descriptor_rect_panel_bundle = UITextDescriptorRectPanelBundle.MakeUITextDescriptorRectPanelBundle(
            UITextDescriptor.MakeUITextDescriptor(Vec4.MakeVec4(1,0,0,1), 32, "Your time:","assets/font/PS2P.ttf",true),
            Rect.MakeRectCentered(
                Vec2.MakeVec2(0.2, 0.15),
                Vec2.MakeVec2(0.2,0.2)
            ),
            PanelAuto.new(true)
        ),
    }
})
table.insert(level,{
    components = {
        uitext_descriptor_rect_panel_bundle = UITextDescriptorRectPanelBundle.MakeUITextDescriptorRectPanelBundle(
            UITextDescriptor.MakeUITextDescriptor(Vec4.MakeVec4(1,0,0,1), 32, "0s","assets/font/PS2P.ttf",true),
            Rect.MakeRectCentered(
                Vec2.MakeVec2(0.6, 0.15),
                Vec2.MakeVec2(0.2,0.2)
            ),
            PanelAuto.new(true)
        ),
        tag_ui_time = TagUITime.new()
    }
})

return level