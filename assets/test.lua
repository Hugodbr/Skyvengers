local nivel = {}

nivel[1] = {
    -- prefab = "assets/prefabs/camera.lua"
    components = {
        position = Position.new(Vec3.MakeVec3(12.0, 12.0, 12.0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1.0, 1.0, 1.0)),
        camera_descriptor = CameraDescriptor.new(90, 0.1, 10000.0),
        light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 100.0, LightTypes.directional);
    }
}

nivel[2] = {
    components = {
        tag_player = TagPlayer.new();
        position = Position.new(Vec3.MakeVec3(0, 0, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1, 1, 1)), --size must be , , units
        rigidbody_kinematic = RigidbodyKinematic.new(0.1, 0.1, 100, 100),--RigidbodyKinematic.new(1, 1, (5, 5, 5, 0), (5, 5, 5, 0)),
        collider_box = ColliderBox.new(Vec3.MakeVec3(1, 1, 1)), --collider size must adjust to aabb
        rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptorAABB("assets/3D/planes/planeG.mesh"),
        collider_autofit = ColliderAutofit.new(),
        velocity = Velocity.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
        acceleration = Acceleration.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
        movement_descriptor = MovementDescriptor.new(20, 20);
    }
}

nivel[3] = {
    components = {
        position = Position.new(Vec3.MakeVec3(0, -10, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(100, 1, 100)), --size must be , , units
        rigidbody_static = RigidbodyStatic.new();
        collider_box = ColliderBox.new(Vec3.MakeVec3(1, 1, 1)), --collider size must adjust to aabb
        rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptorAABB("cube.mesh");
    }

}


return nivel