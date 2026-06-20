-- Camara con su tag
return {
    tag_camera = TagCamera.new(),
    position = Position.new(Vec3(12.0, 12.0, 12.0)),
    orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
    scale = Scale.new(Vec3(1.0, 1.0, 1.0)),
    camera_descriptor = CameraDescriptor.new(90, 0.1, 1000.0),
    light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 100.0, LightTypes.directional);
}