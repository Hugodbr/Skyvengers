local map = {}

map["floor"] = {
    position = Position.new(Vec3.MakeVec3(0,-8.5,0)),
    orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
    scale = Scale.new(Vec3.MakeVec3(193,3,193)), --size must be 193, 3, 193 units
    rigidbody_static = RigidbodyStatic.new(),
    collider_box = ColliderBox.new(Vec3.MakeVec3(193,3,193)), --collider size must adjust to aabb
    rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptor("cube.mesh"),
    collider_autofit = ColliderAutofit.new()
}

map["ceil"] = {
    position = Position.new(Vec3.MakeVec3(0,36,0)),
    orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
    scale = Scale.new(Vec3.MakeVec3(193,3,193)), --size must be 193, 3, 193
    rigidbody_static = RigidbodyStatic.new(),
    collider_box = ColliderBox.new(Vec3.MakeVec3(193,3,193)), --collider size must adjust to aabb
    -- collider_autofit = ColliderAutofit.new() --Does this work with no rendering entity?
}

map["center"] = {
    position = Position.new(Vec3.MakeVec3(0,16,0)),
    scale = Scale.new(Vec3.MakeVec3(73,44.5,104)), --size must be 73,44.5,104
    rigidbody_static = RigidbodyStatic.new(),
    collider_box = ColliderBox.new(Vec3.MakeVec3(73,44.5,104)), --collider size must adjust to aabb
    rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptor("cube.mesh"),
    collider_autofit = ColliderAutofit.new()
}

for i=-1,1,2 do
    -- ".." is string concatenation operator
    map["wallX" .. tostring(i)] ={
        position = Position.new(Vec3.MakeVec3(91*i, 16,0)),
        scale = Scale.new(Vec3.MakeVec3(9,44.5,194)), --size must be 9, 44.5, 194
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(9,44.5,194)), --collider size must adjust to aabb
        rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptor("cube.mesh"),
        collider_autofit = ColliderAutofit.new()
    }
end

for i=-1,1,2 do
    -- ".." is string concatenation operator
    map["wallZ"..tostring(i)] ={
        position = Position.new(Vec3.MakeVec3(0, 16,91*i)),
        scale = Scale.new(Vec3.MakeVec3(194,44.5,9)), --size must be 194, 44.5, 9
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(0,0,0)), --collider size must adjust to aabb
        rendering_entity_descriptor_aabb = RenderingEntityDescriptorAABB.MakeRenderingEntityDescriptor("cube.mesh"),
        collider_autofit = ColliderAutofit.new()
    }
end

local lap_points = {
    Vec3.MakeVec3(0,10,0),
    Vec3.MakeVec3(100,10,0),
    Vec3.MakeVec3(100,10,100),
    Vec3.MakeVec3(0,10,100)
}

for i=1, #lap_points do
    -- ".." is string concatenation operator
    map["LapPoint_"..tostring(i)] = {
        position = Position.new(lap_points[i]),
        lap_point_tag = LapPointTag.new()
    }
end

return map