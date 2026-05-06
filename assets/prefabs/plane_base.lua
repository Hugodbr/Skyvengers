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

local table ={
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1, 1, 1)), --size must be , , units
        -- rigidbody_dynamic = RigidbodyDynamic.new(1.0, 0.9, 1, 100, 10),
        rigidbody_kinematic = RigidbodyKinematic.new(0.3, 0.3, 40 , 20),
        collider_sphere = ColliderSphere.new(1), --collider size must adjust to aabb
        rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptorAABB("assets/3D/planes/planeG.mesh"),
        collider_autofit = ColliderAutofit.new(),
        velocity = Velocity.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
        movement_descriptor = MovementDescriptor.new(40, 1, 10, 1, 15),
        acceleration = Acceleration.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero());
        speaker_bundle_threedimensional = SpeakerBundleThreeDimensional.MakeSpeakerBundleThreeDimensional(
            "thruster.mp3",
            SpeakerFlags.dimensional + SpeakerFlags.loop,
            20.0,    -- volumen
            1.0,    -- distancia mínima (volumen máximo)
            100.0   -- distancia máxima (volumen cero)
        ),
        race_progress = RaceProgress.MakeRaceProgressDefault(),
        plane_tag = PlaneTag.new(),
        particle_generator_descriptor = ParticleGeneratorDescriptor.MakeParticleGeneratorDescriptorDefault(),
}

table.particle_generator_descriptor.type_emitter = EmitterType.point
table.particle_generator_descriptor.type_particle = ParticleType.star
table.particle_generator_descriptor.quota = 150
table.particle_generator_descriptor.active = true
table.particle_generator_descriptor.particle_size = Vec2.MakeVec2(0.1,0.1)
table.particle_generator_descriptor.emission_direction = Vec3.MakeVec3(0,0,-1)
table.particle_generator_descriptor.start_spectrum_initial_color = Vec4.MakeVec4(1,0,0,1)
table.particle_generator_descriptor.end_spectrum_initial_color = Vec4.MakeVec4(1,0,0,1)
table.particle_generator_descriptor.angle = 40
table.particle_generator_descriptor.time_to_live = 0.3
table.particle_generator_descriptor.particles_per_second = 40
table.particle_generator_descriptor.particles_initial_velocity = 5
table.particle_generator_descriptor.force_for_particles_per_second = Vec3.MakeVec3(0,0,0)

return table;