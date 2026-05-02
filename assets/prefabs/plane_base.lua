-- local plane = {}

-- plane["base"] = {
--     components = {
--         tag_player = TagPlayer.new();
--         position = Position.new(Vec3.MakeVec3(0,0,0)),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         scale = Scale.new(Vec3.MakeVec3(5,5,5)), --size must be , , units
--         rigidbody_kinematic = RigidbodyKinematic.MakeRigidbodyKinematicDefault(),--RigidbodyKinematic.new(1, 1, (5, 5, 5, 0), (5, 5, 5, 0)),
--         collider_box = ColliderBox.new(Vec3.MakeVec3(5, 5, 5)), --collider size must adjust to aabb
--         rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptor("cube.mesh"),
--         collider_autofit = ColliderAutofit.new()
--     }
-- }

return {
        position = Position.new(Vec3.MakeVec3(0, 0, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1, 1, 1)), --size must be , , units
        rigidbody_kinematic = RigidbodyKinematic.MakeRigidbodyKinematicDefault(),--RigidbodyKinematic.new(1, 1, (5, 5, 5, 0), (5, 5, 5, 0)),
        collider_box = ColliderBox.new(Vec3.MakeVec3(1, 1, 1)), --collider size must adjust to aabb
        rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptorAABB("assets/3D/planes/planeG.mesh"),
        collider_autofit = ColliderAutofit.new(),
        velocity = Velocity.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
        movement_descriptor = MovementDescriptor.new(20,20),
        acceleration = Acceleration.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero());
    }