return {
    uitext_descriptor_rect_panel_bundle = UITextDescriptorRectPanelBundle.MakeUITextDescriptorRectPanelBundle(
        UITextDescriptor.MakeUITextDescriptor(Vec4.MakeVec4(1,0,0,1), 32, "0s","assets/font/PS2P.ttf",true),
        Rect.MakeRectCentered(
            Vec2.MakeVec2(0.55, 0.15),
            Vec2.MakeVec2(0.2,0.2)
        ),
        PanelAuto.new(true)
    ),
    tag_ui_time = TagUITime.new()
}