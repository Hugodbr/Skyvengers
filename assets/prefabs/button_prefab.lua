table = {
    image_descriptor_rect_panel_bundle = ImageDescriptorRectPanelBundle.MakeImageDescriptorRectPanelBundleVisible(
        "assets/2D/idle.png", Rect.MakeRectCorner(Vec2.MakeVec2(0.0, 0.8), Vec2.MakeVec2(0.3, 0.2)), PanelAuto.new(true)
    ),
    button = Button.MakeButton("assets/2D/idle.png", "assets/2D/hovering.png", "assets/2D/hovering.png")
}

return table;