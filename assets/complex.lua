local nivel = {};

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

local colliders_y = 100;

local map_scale = 500;
-- SUELO GIGANTE
table.insert(nivel,  {
    components = {
        rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("assets/3D/map2/map2.mesh"),
        position = Position.new(Vec3.MakeVec3(0, 0, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(map_scale,-map_scale,map_scale)),
    }
})
--suelo
table.insert(nivel, {
    components = {               
        position = Position.new(Vec3.MakeVec3(-111.676, 0, -171.377)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(500,1,500))
    }
})
--techo
table.insert(nivel, {
    components = {               
        position = Position.new(Vec3.MakeVec3(-111.676, colliders_y/2, -171.377)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(500,1,500))
    }
})

table.insert(nivel, {
    components = {               
        position = Position.new(Vec3.MakeVec3(-111.676, colliders_y, -171.377)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(25,100,250))
    }
})
table.insert(nivel, {
    components = {tag_helper = TagHelper.new(),  
        position = Position.new(Vec3.MakeVec3(108.123, colliders_y, 125.422)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(25,100,250))
    }
})
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(106.523, colliders_y, -312.982)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(250,100,25))
    }
})
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-1.9237, colliders_y, -29.1781)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(44,100,220))
    }
})
table.insert(nivel, {
    components = { 
        position = Position.new(Vec3.MakeVec3(-127.323, colliders_y, 261.621)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(250,100,25))
    }
})
table.insert(nivel, {
    components = { 
        position = Position.new(Vec3.MakeVec3(-278.925, colliders_y, 168.22)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(25,100,125))
    }
})
table.insert(nivel, {
    components = { 
        position = Position.new(Vec3.MakeVec3(-212.325, colliders_y, 54.2196)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(125,100,25))
    }
})
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(-101.924, colliders_y, 155.62)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(120,100,40))
    }
})
table.insert(nivel, {
    components = { 
        position = Position.new(Vec3.MakeVec3(95.3238, colliders_y, -209.181)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(120,100,40))
    }
})
table.insert(nivel, {
    components = { 
        position = Position.new(Vec3.MakeVec3(277.277, colliders_y, -225.381)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(25,100,125))
    }
})
table.insert(nivel, {
    components = { 
        position = Position.new(Vec3.MakeVec3(207.677, colliders_y, -101.18)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(125,100,25))
    }
})
-- (UP) WILL EXPLODE OTHERWISE

-- FINISH LINE
table.insert(nivel, {
    components = {
        finish_line = FinishLine.new(3),
        position = Position.new(Vec3.MakeVec3(63.001, colliders_y, 80.9001)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        sensor_box = SensorBox.new(Vec3.MakeVec3(30, 100, 10))
    }
})

local waypoints_pos = {
    Vec3.MakeVec3(48.973, 14.501,56.94),--1
    Vec3.MakeVec3(47.877, 12.393,5.1873),--2
    Vec3.MakeVec3(47.877, 12.393,-77.805),--3
    Vec3.MakeVec3(47.877, 20.477,-135.67),--4
    Vec3.MakeVec3(33.835, 12.933,-178.17),--5
    Vec3.MakeVec3(-35.496,12.862,-180.35),--6
    Vec3.MakeVec3(-98.274,12.862,-187.07),--7
    Vec3.MakeVec3(-160.25,12.862,-182.13),--8
    Vec3.MakeVec3(-160.35, 6.987, -111.35),--9
    Vec3.MakeVec3(-111.38,11.041,-103.02),--10
    Vec3.MakeVec3(-51.85,11.041, -100.02),--11
    Vec3.MakeVec3(-51.85,11.041, -43.707),--12
    Vec3.MakeVec3(-51.85, 11.041, 7.4668),--13
    Vec3.MakeVec3(-51.85, 11.041, 79.268),--14
    Vec3.MakeVec3(-51.85,11.041,132.69),--15
    Vec3.MakeVec3(-2.84,15.463,144.05),--16
    Vec3.MakeVec3(16.895,20.707,150.22),--17
    Vec3.MakeVec3(57.72,10.996,149.25),--18
    Vec3.MakeVec3(134.17,10.996,149.25),--19
    Vec3.MakeVec3(153.63,10.996,134.89),--20
    Vec3.MakeVec3(154.52,10.996,65.102)--21
}

-- WAYPOINTS
for i=1, #waypoints_pos,1 do
    table.insert(nivel, {
        components = {
            position = Position.new(waypoints_pos[i]),
            waypoint_tag = WaypointTag.new(i);
        }
    })
end

local starting_position = {
    Vec3.MakeVec3(89.307, 9.4551, 54.508),
    Vec3.MakeVec3(93.962, 9.4551, 64.993),
    Vec3.MakeVec3(99.042, 9.4551, 54.508),
    Vec3.MakeVec3(102.7,  9.4551, 64.993),
    Vec3.MakeVec3(107.94, 9.4551, 54.508),
    Vec3.MakeVec3(112.6,  9.4551, 64.993)
}

--index 1..n
local player_starting_pos_idx = 6;
-- player
table.insert(nivel, {        
    prefab = "assets/prefabs/plane_base.lua",
    components = {
        position = Position.new(starting_position[player_starting_pos_idx]),
        tag_player = TagPlayer.new();  
    }  
})
--enemies
for i=1,#starting_position,1 do
    if i==player_starting_pos_idx then i=i+1 end;--skip player pos
    if i > #starting_position then break end;
    table.insert(nivel, {        
        prefab = "assets/prefabs/plane_base.lua",
        components = {
            position = Position.new(starting_position[i]),
        }  
    })
end

return nivel;