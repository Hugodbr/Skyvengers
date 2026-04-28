return {
    uitext_descriptor_rect_panel_bundle = UITextDescriptorRectPanelBundle.MakeUITextDescriptorRectPanelBundle(
        UITextDescriptor.MakeUITextDescriptor(Vec4.MakeVec4(1,0,0,1), 32, "1st","assets/font/PS2P.ttf",true),
        Rect.MakeRectCorner(
            Vec2.MakeVec2(0.8,0.05),
            Vec2.MakeVec2(0.2,0.2)
        ),
        PanelAuto.new(true)
    ),
    tag_ui_ranking = TagUIRanking.new()
}