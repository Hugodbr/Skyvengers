local nivel = {}

-- CONFIGURACIÓN
-- nivel[#nivel+1] = {
--     sky_dome = {
--         textura = "assets/img/SNOPI.jpg",
--         curvatura = 30.0,
--         repeticion = 1.0
--     }
-- }

--ONLY TOUCH THIS (Estos parametros no funcionan de forma fiable ;-;)
collider_scale = 1
collider_offset = Vec3.MakeVec3(0,0,200)
map_scale = 1;
map_base_pos = Vec3.MakeVec3(0,0,0)

local pi = 3.14159265359
--DO NOT MODIFY (Just readjusting)
collider_scale = collider_scale*map_scale;
--collider_offset = Vec3.MakeVec3(collider_offset.x*collider_scale, collider_offset.y*collider_scale, collider_offset.z*collider_scale);
collider_offset = Vec3.MakeVec3(collider_offset.x+map_base_pos.x, collider_offset.y+map_base_pos.y, collider_offset.z+map_base_pos.z);

-- LUZ PRINCIPAL
table.insert(nivel, 
{
    components = {
        -- tipo 0 (LT_POINT), color blanco, distancia
        light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 1000, LightTypes.point),
        --light = Light.new(0, Vec3.MakeVec3(1.0, 1.0, 1.0), 1000.0),
        position = Position.new(Vec3.MakeVec3(0.0, 50.0, 0.0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1.0, 1.0, 1.0)),
        -- camera_descriptor = CameraDescriptor.new(90, 0.1, 10000.0),
    }
})

-- SUELO GIGANTE
table.insert(nivel,  {
    components = {
        rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("assets/3D/map/map.mesh"),
        position = Position.new(Vec3.MakeVec3(0, 0, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
    }
})

--test
-- BOXES --

-- FINISH LINE
table.insert(nivel, {
    components = {
        waypoint_tag = WaypointTag.new(0);
        finish_line = FinishLine.new(3),
        position = Position.new(Vec3.MakeVec3(-48.524, 16.7, 26.3)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        sensor_box = SensorBox.new(Vec3.MakeVec3(18, 31, 3))
    }
})

-- Cube
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(0.0590, 11.0633, 2.7388)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(32.0563, 32.0563, 67.7132))
    }
})

-- Cube.002
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(72.6815, 7.0914, 1.9949)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(16.4970, 16.4970, 142.0597))
    }
})

-- Cube.003
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-72.0049, 7.0914, 1.9949)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(16.4970, 16.4970, 142.0597))
    }
})

-- Cube.004 (floor)
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(0, -18, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(150, 9, 150))
    }
})

-- teto
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(0.2098, 31.0350, 1.5748)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(84.3593, 8.4589, 142.0597))
    }
})

-- passarela
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(43.1330, 6.3904, 2.4414)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(15.9714, 1.0537, 1.0537))
    }
})

-- passarela.001
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(43.1330, -3.0762, 2.4414)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(15.9714, 1.0537, 1.0537))
    }
})

-- passarela.002
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(43.1330, 2.9297, 46.2617)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(15.9714, 1.0537, 1.0537))
    }
})

-- passarela.003
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(43.1330, 1.0774, -45.0227)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(15.9714, 1.0537, 1.0537))
    }
})

-- passarela.004
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-43.6401, 0.5041, -0.0509)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(15.9714, 1.8308, 1.8308))
    }
})

-- passarela.005
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-43.0566, 6.3697, 46.3341)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(15.9714, 1.0537, 1.0537))
    }
})

-- passarela.006
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(4.4340, 9.3857, -108.6155)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(1.0537, 1.0537, 15.9714))
    }
})

-- passarela.007
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(4.4340, -6.0513, -108.6155)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(1.0537, 1.0537, 15.9714))
    }
})

-- passarela.008
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-4.0928, -2.9320, 108.6372)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(1.0537, 1.0537, 15.9715))
    }
})

-- CAPSULES (large columns, radius ~10.43) --

-- Cylinder
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(55.5644, 5.7166, 99.0433)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.001
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(43.6724, 5.7166, 113.5780)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.002
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(29.1377, 5.7166, 122.8274)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.003
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(11.2996, 5.7166, 128.7734)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.004
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-6.5384, 5.7166, 130.0947)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.005
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-24.3765, 5.7166, 124.8094)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.006
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-40.8932, 5.7166, 112.9173)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.008
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-54.1066, 5.7166, 99.0433)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.3051)
    }
})

-- Cylinder.009
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(11.2996, 5.7166, -127.5660)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.010
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(29.1377, 5.7166, -120.2987)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.011
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(29.1377, 5.7166, -120.2987)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.012
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(43.6724, 5.7166, -111.0493)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.013
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(55.5644, 5.7166, -97.1753)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.015
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-54.1066, 5.7166, -96.8400)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.016
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-42.1289, 5.7166, -111.0493)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.017
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-28.3988, 5.7166, -123.4972)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- Cylinder.018
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-9.8515, 5.7166, -127.5660)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(10.4276, 20.0635)
    }
})

-- CAPSULES (large ring cylinders, radius ~32.24) --

-- Cylinder.019
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-0.2823, 20.9209, -64.2810)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(32.2382, 33.6981)
    }
})

-- Cylinder.020
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-0.2823, 20.9209, 64.8625)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(32.2382, 33.6981)
    }
})

-- CAPSULES (small decorative poles, radius ~1.70) --

-- Cylinder.007
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-43.8764, 8.5170, -60.3823)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(1.6992, 17.4508)
    }
})

-- Cylinder.021
table.insert(nivel, {
    components = {
        tag_helper = TagHelper.new(); 
        position = Position.new(Vec3.MakeVec3(-43.8764, 8.5170, -19.7781)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(1.6992, 17.4508)
    }
})

-- Cylinder.022
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-43.5117, 8.5170, 27.5125)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(1.6992, 17.4508)
    }
})

-- Cylinder.023
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-43.5117, 8.5170, 68.9631)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(1.6992, 17.4508)
    }
})

-- Cylinder.024
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-43.5117, 8.5170, 109.5032)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(1.6992, 17.4508)
    }
})

-- Cylinder.025 (duplicate of Cylinder.024)
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-43.5117, 8.5170, 109.5032)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_capsule = ColliderCapsule.new(1.6992, 17.4508)
    }
})

local waypoints_data = {
    {pos = Vec3.MakeVec3(-48.524, 14.227,70.664), ori = Quaternion.MakeQuaternionIdentity()},--1
    {pos = Vec3.MakeVec3(-28.414, 14.227,99.243), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/6)},--2 (C1)
    {pos = Vec3.MakeVec3(28.313,14.227,102.6), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),-pi/6)},--3 (C2)
    {pos = Vec3.MakeVec3(51.955, 14.227,58.923), ori = Quaternion.MakeQuaternionIdentity()},--4
    {pos = Vec3.MakeVec3(51.303, 14.227,-22.191), ori = Quaternion.MakeQuaternionIdentity()},--5
    {pos = Vec3.MakeVec3(50.385,14.227,-82.283), ori = Quaternion.MakeQuaternionIdentity()},--6
    {pos = Vec3.MakeVec3(19.709, 14.227,-107.67), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/6)},--7 (C3)
    {pos = Vec3.MakeVec3(-27.792,14.227,-100.45), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),-pi/6)},--8 (C4)
    {pos = Vec3.MakeVec3(-48.524, 14.227,-59.987), ori = Quaternion.MakeQuaternionIdentity()},--9
}

-- WAYPOINTS
for i=1, #waypoints_data,1 do
    table.insert(nivel, {
        components = {
            -- world_image_descriptor = WorldImageDescriptor.MakeWorldImageDescriptor("assets/img/"..i..".png"),
            -- rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("assets/3D/planes/planeG.mesh"),
            -- scale = Scale.new(Vec3.MakeVec3(30,30,30)),
            sensor_box = SensorBox.new(Vec3.MakeVec3(25, 32, 5)),
            position = Position.new(waypoints_data[i].pos),
            orientation = Orientation.new(waypoints_data[i].ori),
            scale = Scale.new(Vec3.MakeVec3(1,1,1)),
            waypoint_tag = WaypointTag.new(i);
            rigidbody_static = RigidbodyStatic.new(),
        }
    })
end



-- table.insert(nivel,  {
--     components = {
--         position = Position.new(Vec3.MakeVec3(0.0590, 18.5517, 2.1517)),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         velocity = Velocity.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
--         acceleration = Acceleration.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
--         scale = Scale.new(Vec3.MakeVec3(1,1,1)),
--         rigidbody_kinematic = RigidbodyKinematic.new(0.1, 0.1, 100, 100),
--         collider_box = ColliderBox.new(Vec3.MakeVec3(32.0564, 32.0564, 67.7133))
--     }
-- })

-- table.insert(nivel,  {
--     components = {
--         position = Position.new(Vec3.MakeVec3(72.6815, 14.5798, 1.4079)),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         velocity = Velocity.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
--         acceleration = Acceleration.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
--         scale = Scale.new(Vec3.MakeVec3(1,1,1)),
--         rigidbody_kinematic = RigidbodyKinematic.new(0.1, 0.1, 100, 100),
--         collider_box = ColliderBox.new(Vec3.MakeVec3(16.4970, 16.4970, 142.0597))
--     }
-- })

-- table.insert(nivel,  {
--     components = {
--         position = Position.new(Vec3.MakeVec3(-72.0049, 14.5798, 1.4079)),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         velocity = Velocity.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
--         acceleration = Acceleration.new(Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero(),Vec3.MakeVec3Zero()),
--         scale = Scale.new(Vec3.MakeVec3(1,1,1)),
--         rigidbody_kinematic = RigidbodyKinematic.new(0.1, 0.1, 100, 100),
--         collider_box = ColliderBox.new(Vec3.MakeVec3(16.4970, 16.4970, 142.0597))
--     }
-- })
-- --Center
-- table.insert(nivel,  {
--     components = {
--         position = Position.new(Vec3.MakeVec3(collider_offset.x, collider_offset.y, collider_offset.z-(178*collider_scale))),
--         collider_box = ColliderBox.new(Vec3.MakeVec3(collider_scale*32, collider_scale*32, collider_scale*68)),
--         rigidbody_static = RigidbodyStatic.new(),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         scale = Scale.new(Vec3.MakeVec3(1,1,1))
--     }
-- })
-- -- Center border up
-- table.insert(nivel, {
--     components = {
--         position = Position.new(Vec3.MakeVec3(collider_offset.x, collider_offset.y, collider_offset.z-(collider_scale*116))),
--         collider_capsule = ColliderCapsule.new(collider_scale*16, collider_scale*40),
--         rigidbody_static = RigidbodyStatic.new(),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         scale = Scale.new(Vec3.MakeVec3(1,1,1))
--     }
-- })
-- --Center Border down
-- table.insert(nivel,  {
--     components = {
--         position = Position.new(Vec3.MakeVec3(collider_offset.x, collider_offset.y, collider_offset.z-(collider_scale*224))),
--         collider_capsule = ColliderCapsule.new(collider_scale*16, collider_scale*40),
--         rigidbody_static = RigidbodyStatic.new(),
--         orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--         scale = Scale.new(Vec3.MakeVec3(1,1,1))
--     }
-- })

-- --L & R Walls
-- for mult=-1,1,2 do
--     table.insert(nivel, {
--         components = {
--             position = Position.new(Vec3.MakeVec3(collider_offset.x + (mult*(collider_scale*72)),collider_offset.y+(collider_scale*17),collider_offset.z-(collider_scale*178))),
--             collider_box = ColliderBox.new(Vec3.MakeVec3(collider_scale*16, collider_scale*16, collider_scale*142)),
--             rigidbody_static = RigidbodyStatic.new(),
--             orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--             scale = Scale.new(Vec3.MakeVec3(1,1,1))
--         }
--     })
-- end

-- local cilinder_list = {
--     Vec3.MakeVec3(-55,16,-81),
--     Vec3.MakeVec3(-43,16,-66),
--     Vec3.MakeVec3(-30,16,-57),
--     Vec3.MakeVec3(-11,16,-51),
--     Vec3.MakeVec3(-11,16,-307),
--     Vec3.MakeVec3(-30,16,-300),
--     Vec3.MakeVec3(-43,16,-291),
--     Vec3.MakeVec3(-55,16,-277)
-- }
-- --Border exterior colliders
-- for i=1,#cilinder_list do
--     for x=-1,1,2 do
--     table.insert(nivel,  {
--         components = {
--             position = Position.new(Vec3.MakeVec3(collider_offset.x+(x*(collider_scale*cilinder_list[i].x)),collider_offset.y+(collider_scale*cilinder_list[i].y),collider_offset.z+(collider_scale*cilinder_list[i].z))),
--             collider_capsule = ColliderCapsule.new(collider_scale*16, collider_scale*40),
--             rigidbody_static = RigidbodyStatic.new(),
--             orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
--             scale = Scale.new(Vec3.MakeVec3(1,1,1))
--         }
--     })
--     end
-- end

-- player
local player_starting_pos = Vec3.MakeVec3(-37.4, 10.2, 5.54);
table.insert(nivel, {        
    prefab = "assets/prefabs/plane_base.lua",
    components = {
        position = Position.new(player_starting_pos),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        tag_player = TagPlayer.new(),
        movement_descriptor = MovementDescriptor.new(40, 1, 10, 1, 15)
    }  
})

-- música de fondo
table.insert(nivel,{
    components = {
        speaker_bundle_flat = SpeakerBundleFlat.MakeSpeakerBundleFlat(
            "funk.mp3",
            SpeakerFlags.loop,
            0.1
        ),
        speaker_tag = SpeakerTag.new()
    }
})

-- x is Left-Right, z is forward backward
local enemy_offsets = {
    Vec3.MakeVec3(0,0,-2),
    Vec3.MakeVec3(0,0,2),
    Vec3.MakeVec3(-2,0,1),
    Vec3.MakeVec3(2,0,1)
}

for i=1,#enemy_offsets do
    new_pos = Vec3.MakeVec3(
        player_starting_pos.x + enemy_offsets[i].x,
        player_starting_pos.y + enemy_offsets[i].y,
        player_starting_pos.z + enemy_offsets[i].z
    )
    table.insert(nivel, {
        prefab = "assets/prefabs/plane_base.lua",
        components={
            position = Position.new(new_pos),
            tag_enemy = TagEnemy.new(),
            orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
            movement_descriptor = MovementDescriptor.new(40, 1, 10, 1, 15)
        }
    })
end

-- -- Se colocan a izquierda y derecha del player
-- local enemy_list = {
--     Vec3.MakeVec3(-20 , 0, 0),
--     Vec3.MakeVec3(-10 , 0, 0),
--     Vec3.MakeVec3(10 , 0, 0),
--     Vec3.MakeVec3(20 , 0, 0),
-- }

-- for i=1,#enemy_list do
--     table.insert(nivel, {
--         prefab = "assets/prefabs/plane_base.lua",
--         components = {};
--     })
-- end


return nivel

-------------------------------------------------------------------------------------------------------------------------------------------
--[[ CODIGO ANTIGUO (NO OS LO BORROR POR SI ACASO)
local nivel = {}

-- Configuración general
nivel["Configuracion"] = {
    
    -- sky_dome = { 
    --     textura = "assets/2D/towers.jpg", 
    --     curvatura = 30.0, 
    --     repeticion = 1.0 
    -- }
    --     
    sky_plane = {
        curvatura = 1.0,
        textura = "assets/2D/towers.jpg",
        repeticion = 1000,
        segmentos_en_y = 100,
        segmentos_en_x = 100,
        dibujar_primero = true,
        escala = 1000
    }
}

-- Camara con su tag
nivel["CamaraPrincipal"] = {
    -- prefab = "assets/prefabs/camera.lua"
    components = {
        position = Position.new(Vec3(12.0, 12.0, 12.0)),
        orientation = Orientation.make_orientation_default(),
        scale = Scale.new(Vec3(1.0, 1.0, 1.0)),
        camera = Camera.new(),
        light = Light.new(0, Vec3(1,1,1), 10000.0)
    }
}

-- jugador en la coordenada X=500
nivel["Plane"] = {
    components = {
        -- posicion, usa el Vec3 que le enseñamos
        position = Position.new(Vec3(0.0, 2.0, 0.0)),
        orientation = Orientation.make_orientation_default(),
        scale = Scale.new(Vec3(1.0, 1.0, 1.0)),
        -- world_image = Image2d.new("assets/2D/stone_bricks.png"),
        -- prueba de audio
        -- speaker = Speaker.new("sound.wav")
        rendering_entity = RenderingEntity.new("assets/3D/plane.mesh"),
        rigidbody_kinematic = Rigidbody_kinematic.new(),

        collider_box = Collider_box.new()
    }
}
nivel["Plane"].components.rigidbody_kinematic.linear_damping_coef = 0.1
nivel["Plane"].components.rigidbody_kinematic.angular_damping_coef = 0.1

nivel["Floor"] = {
    components = {
        rendering_entity = RenderingEntity.new("cube.mesh");
        position = Position.new(Vec3(0.0, -0.5, 0.0)),
        orientation = Orientation.make_orientation_default(),
        scale = Scale.new(Vec3(100.0, 1.0, 100.0)),
        rigidbody_static = Rigidbody_static.new(),
        collider_box = Collider_box.new()
    }
}
return nivel
--]]