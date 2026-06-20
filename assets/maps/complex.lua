local nivel = {};
local pi = 3.14159265359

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

table.insert(nivel, 
{
    components = {
        -- tipo 0 (LT_POINT), color blanco, distancia
        light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 3000, LightTypes.point),
        --light = Light.new(0, Vec3.MakeVec3(1.0, 1.0, 1.0), 1000.0),
        position = Position.new(Vec3.MakeVec3(-500.0, 500.0, -500.0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1.0, 1.0, 1.0)),
        -- camera_descriptor = CameraDescriptor.new(90, 0.1, 10000.0),
    }
})

table.insert(nivel, 
{
    components = {
        -- tipo 0 (LT_POINT), color blanco, distancia
        light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 3000, LightTypes.point),
        --light = Light.new(0, Vec3.MakeVec3(1.0, 1.0, 1.0), 1000.0),
        position = Position.new(Vec3.MakeVec3(0.0, 500.0, 0.0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1.0, 1.0, 1.0)),
        -- camera_descriptor = CameraDescriptor.new(90, 0.1, 10000.0),
    }
})

-- TECHO INVISIBLE
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(0, 100, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        collider_box = ColliderBox.new(Vec3.MakeVec3(600,50,600)),
    }
})

local map_scale = 500;
-- SUELO GIGANTE
table.insert(nivel,  {
    components = {
        rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("assets/3D/map3/Cube.002.mesh"),
        position = Position.new(Vec3.MakeVec3(0, 0, 0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1, 1, 1)),
    }
})

local finish_line_pos = Vec3.MakeVec3(-33.4162, 11.997778, 33.910110)

-- FINISH LINE
table.insert(nivel, {
    components = {
        waypoint_tag = WaypointTag.new(0);
        finish_line = FinishLine.new(3),
        position = Position.new(finish_line_pos),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1)),
        rigidbody_static = RigidbodyStatic.new(),
        sensor_box = SensorBox.new(Vec3.MakeVec3(3.061256, 160, 240.344927))
    }
})

local min_dancing_sinbad_x = -20;
local max_dancing_sinbad_x = 20;
local sinbad_x_delta = 5;

finish_line_pos.y = 3.5

for i=min_dancing_sinbad_x,max_dancing_sinbad_x,sinbad_x_delta do
    table.insert(nivel, {
        components = {
            scale = Scale.new(Vec3.MakeVec3(0.5,0.5,0.5)),
            position = Position.new(Vec3.MakeVec3(finish_line_pos.x+i, finish_line_pos.y, finish_line_pos.z-i)),
            orientation = Orientation.new(Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/6)),
            rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("Sinbad.mesh"),
            dancing_sinbad_tag = DancingSinbadTag.new();
        }
    })
end
-- finish_line_pos.y = 20

-- for i=min_dancing_sinbad_x,max_dancing_sinbad_x,sinbad_x_delta do
--     table.insert(nivel, {
--         components = {
--             position = Position.new(Vec3.MakeVec3(finish_line_pos.x+i, finish_line_pos.y, finish_line_pos.z)),
--             orientation = Orientation.new(Quaternion.FromAxisAngle(Vec3.MakeVec3(1, 0, 0),pi)),
--             rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("Sinbad.mesh"),
--             dancing_sinbad_tag = DancingSinbadTag.new();
--         }
--     })
-- end

---------------------------
---------------------------
---------------------------
---------------------------
local nivel_objects = {
    -- PLANE
    { pos = Vec3.MakeVec3(-19.342280, 6.281910, 61.638272), orient = Quaternion.MakeQuaternion(-0.000000, 0.327069, 0.000000, 0.945001), he = Vec3.MakeVec3(0.940000, 0.195000, 1.210000) },
    -- Wall1
    { pos = Vec3.MakeVec3(-14.664137, 5.356750, -4.506407), orient = Quaternion.MakeQuaternion(0.645939, 0.287687, -0.287686, 0.645938), he = Vec3.MakeVec3(4.235250, 4.235250, 4.235249) },
    -- Floor1
    { pos = Vec3.MakeVec3(-239.282081, -0.000000, 32.868653), orient = Quaternion.MakeQuaternion(0.000000, 0.707107, 0.707107, 0.000000), he = Vec3.MakeVec3(257.506646, 220.336074, 1.000000) },
    -- Wall1.001
    { pos = Vec3.MakeVec3(-77.619660, 5.356749, 6.464848), orient = Quaternion.MakeQuaternion(-0.645938, 0.287687, 0.287687, 0.645939), he = Vec3.MakeVec3(4.235250, 4.235252, 4.235250) },
    -- rodape.002
    { pos = Vec3.MakeVec3(16.711218, 0.000000, 26.898925), orient = Quaternion.MakeQuaternion(0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(18.224566, 229.407348, 1.000000) },
    -- WallR
    { pos = Vec3.MakeVec3(-490.257233, 160.882912, 41.518166), orient = Quaternion.MakeQuaternion(0.000000, 0.707107, 0.707107, 0.000000), he = Vec3.MakeVec3(14.428131, 235.397911, 159.452477) },
    -- WallL
    { pos = Vec3.MakeVec3(32.492539, 160.882912, 41.518166), orient = Quaternion.MakeQuaternion(0.000000, 0.707107, 0.707107, 0.000000), he = Vec3.MakeVec3(14.428123, 235.397911, 159.452477) },
    -- WallB
    { pos = Vec3.MakeVec3(-229.066742, 160.882919, -198.513321), orient = Quaternion.MakeQuaternion(0.000000, -0.707107, 0.000000, 0.707107), he = Vec3.MakeVec3(14.428123, 159.452469, 276.706207) },
    -- Wallf
    { pos = Vec3.MakeVec3(-229.066742, 160.882919, 262.212211), orient = Quaternion.MakeQuaternion(0.000000, -0.707107, 0.000000, 0.707107), he = Vec3.MakeVec3(14.428123, 159.452469, 276.706208) },
    -- Object_74.001
    { pos = Vec3.MakeVec3(-312.887561, 22.701337, 90.417389), orient = Quaternion.MakeQuaternion(0.030504, -0.030504, -0.706449, 0.706449), he = Vec3.MakeVec3(20.621402, 23.591796, 23.467242) },
    -- Object_80.001
    { pos = Vec3.MakeVec3(-300.365265, 25.767382, 32.796257), orient = Quaternion.MakeQuaternion(0.686295, 0.686295, -0.170290, 0.170290), he = Vec3.MakeVec3(3.238190, 41.230591, 41.235053) },
    -- Object_74.002
    { pos = Vec3.MakeVec3(-248.855519, 22.701337, 131.926511), orient = Quaternion.MakeQuaternion(0.030505, -0.030504, -0.706448, 0.706448), he = Vec3.MakeVec3(20.621402, 23.591825, 23.467239) },
    -- Object_74.003
    { pos = Vec3.MakeVec3(-245.796702, 22.701337, 81.386186), orient = Quaternion.MakeQuaternion(-0.137479, 0.137479, -0.693613, 0.693613), he = Vec3.MakeVec3(20.621402, 23.591821, 23.467235) },
    -- Object_74.004
    { pos = Vec3.MakeVec3(-202.267262, 22.701337, 131.926511), orient = Quaternion.MakeQuaternion(0.030504, -0.030504, -0.706449, 0.706449), he = Vec3.MakeVec3(20.621402, 23.591809, 23.467241) },
    -- Object_74.005
    { pos = Vec3.MakeVec3(-152.064016, 22.701337, 131.929891), orient = Quaternion.MakeQuaternion(0.095205, -0.095205, -0.700668, 0.700668), he = Vec3.MakeVec3(20.621402, 23.591813, 23.467237) },
    -- Object_80.002
    { pos = Vec3.MakeVec3(-142.400741, 48.745903, 161.838138), orient = Quaternion.MakeQuaternion(-0.010489, -0.010489, -0.707029, 0.707029), he = Vec3.MakeVec3(3.238190, 41.230576, 41.235054) },
    -- Object_74.006
    { pos = Vec3.MakeVec3(-240.211527, 64.139385, 111.660262), orient = Quaternion.MakeQuaternion(0.103651, -0.103651, -0.699469, 0.699469), he = Vec3.MakeVec3(20.621403, 23.591805, 23.467246) },
    -- rodape.003
    { pos = Vec3.MakeVec3(-475.354095, 0.000000, 26.898925), orient = Quaternion.MakeQuaternion(0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(18.224566, 229.407348, 1.000000) },
    -- rodape
    { pos = Vec3.MakeVec3(-242.655212, 0.000000, -181.927978), orient = Quaternion.MakeQuaternion(0.707107, 0.707107, 0.000000, 0.000000), he = Vec3.MakeVec3(18.224566, 267.303864, 1.000016) },
    -- rodape.001
    { pos = Vec3.MakeVec3(-242.655212, 0.000000, 247.953827), orient = Quaternion.MakeQuaternion(0.707107, 0.707107, 0.000000, 0.000000), he = Vec3.MakeVec3(18.224566, 267.303864, 1.000015) },
    -- K_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-60.622231, 8.568767, 68.275848), orient = Quaternion.MakeQuaternion(-0.415346, 0.572266, 0.572265, 0.415346), he = Vec3.MakeVec3(7.306568, 7.306570, 7.306568) },
    -- S_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-59.009208, 8.117863, 86.508202), orient = Quaternion.MakeQuaternion(-0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(7.306569, 7.306564, 7.306568) },
    -- Y_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-73.403045, 8.474342, 53.373482), orient = Quaternion.MakeQuaternion(-0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(7.306567, 7.306565, 7.306562) },
    -- Object_80.003
    { pos = Vec3.MakeVec3(-55.873351, 48.745903, 161.838138), orient = Quaternion.MakeQuaternion(-0.010489, -0.010489, -0.707029, 0.707029), he = Vec3.MakeVec3(3.238190, 41.230577, 41.235054) },
    -- Object_74.007
    { pos = Vec3.MakeVec3(-50.165642, 22.701337, 121.477652), orient = Quaternion.MakeQuaternion(0.095205, -0.095205, -0.700668, 0.700668), he = Vec3.MakeVec3(20.621402, 23.591805, 23.467235) },
    -- G_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-79.815186, 10.216090, -26.172218), orient = Quaternion.MakeQuaternion(-0.681885, 0.187170, 0.187170, 0.681885), he = Vec3.MakeVec3(9.189598, 9.189598, 9.189597) },
    -- H_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-133.041729, 10.562879, 2.952351), orient = Quaternion.MakeQuaternion(-0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(9.189598, 9.189594, 9.189595) },
    -- O_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-109.458877, 10.070955, -14.943810), orient = Quaternion.MakeQuaternion(-0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(9.189598, 9.189599, 9.189595) },
    -- U_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-63.062977, 10.497794, -41.147430), orient = Quaternion.MakeQuaternion(-0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(9.189597, 9.189594, 9.189592) },
    -- K_low_DCletterblocks_0.002
    { pos = Vec3.MakeVec3(-97.778626, 8.568768, 169.330002), orient = Quaternion.MakeQuaternion(-0.597469, -0.378194, -0.378194, 0.597469), he = Vec3.MakeVec3(7.306567, 7.306572, 7.306567) },
    -- S_low_DCletterblocks_0.002
    { pos = Vec3.MakeVec3(-101.687958, 8.117863, 151.448792), orient = Quaternion.MakeQuaternion(0.530721, -0.467263, 0.467263, 0.530721), he = Vec3.MakeVec3(7.306565, 7.306572, 7.306569) },
    -- Y_low_DCletterblocks_0.002
    { pos = Vec3.MakeVec3(-83.213197, 8.474342, 182.493515), orient = Quaternion.MakeQuaternion(-0.530722, -0.467263, -0.467264, 0.530720), he = Vec3.MakeVec3(7.306573, 7.306591, 7.306585) },
    -- P_low_DCletterblocks_0.001
    { pos = Vec3.MakeVec3(-97.203445, 37.900883, 169.158600), orient = Quaternion.MakeQuaternion(-0.500000, 0.500000, 0.500000, 0.500000), he = Vec3.MakeVec3(7.306564, 7.306565, 7.306568) },
    -- P_low_DCletterblocks_0.002
    { pos = Vec3.MakeVec3(-97.861191, 23.090405, 166.434143), orient = Quaternion.MakeQuaternion(0.417635, 0.570597, 0.570597, -0.417635), he = Vec3.MakeVec3(7.306572, 7.306572, 7.306571) },
    -- Object_74.008
    { pos = Vec3.MakeVec3(-271.974149, 66.140213, 65.976963), orient = Quaternion.MakeQuaternion(0.154715, -0.013287, -0.706982, 0.689973), he = Vec3.MakeVec3(20.621404, 23.591792, 23.467239) },
    -- Object_80.004
    { pos = Vec3.MakeVec3(-264.061959, 16.557450, -13.509652), orient = Quaternion.MakeQuaternion(0.698357, 0.698357, -0.110892, 0.110892), he = Vec3.MakeVec3(3.238198, 41.230584, 41.235053) },
    -- Cube.001
    { pos = Vec3.MakeVec3(-115.100014, 44.156629, -34.514183), orient = Quaternion.MakeQuaternion(0.000000, 0.707107, 0.707107, 0.000000), he = Vec3.MakeVec3(49.548271, 127.986381, 22.474139) },
    -- Cube.002
    { pos = Vec3.MakeVec3(-112.562474, 32.116481, 219.648072), orient = Quaternion.MakeQuaternion(0.000000, 0.707107, 0.707107, 0.000000), he = Vec3.MakeVec3(67.863034, 25.523316, 30.620747) },
}

for _, o in ipairs(nivel_objects) do
    table.insert(nivel, {
        components = {
            position = Position.new(o.pos),
            orientation = Orientation.new(o.orient),
            scale = Scale.new(Vec3.MakeVec3(1,1,1)),
            rigidbody_static = RigidbodyStatic.new(),
            collider_box = ColliderBox.new(o.he),
        }
    })
end
---------------------------
---------------------------
---------------------------
---------------------------

-------------------
-------------------
local nivel_objects = {
    -- Cylinder
    { pos = Vec3.MakeVec3(-74.892031, 11.370609, 77.077711), radius = 3.848620, half_height = 10.963780 },
    -- Cylinder.001
    { pos = Vec3.MakeVec3(-154.648081, 11.370609, 77.657957), radius = 3.848620, half_height = 10.963780 },
}

for _, o in ipairs(nivel_objects) do
    table.insert(nivel, {
        components = {
            position = Position.new(o.pos),
            orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
            scale = Scale.new(Vec3.MakeVec3(1,1,1)),
            rigidbody_static = RigidbodyStatic.new(),
            collider_capsule = ColliderCapsule.new(o.radius, o.half_height),
        }
    })
end

local nivel_objects = {
    -- Col1
    { pos = Vec3.MakeVec3(4.536005, 7.018022, 12.754144), radius = 3.577449, half_height = 7.055168 },
    -- Col1.001
    { pos = Vec3.MakeVec3(-125.710776, 18.383021, 112.883769), radius = 8.917789, half_height = 17.586978 },
    -- Col1.002
    { pos = Vec3.MakeVec3(-115.288089, 18.383018, 112.883773), radius = 8.917697, half_height = 17.586991 },
    -- Col1.003
    { pos = Vec3.MakeVec3(-105.672641, 18.383018, 112.883773), radius = 8.917697, half_height = 17.586991 },
    -- Col1.004
    { pos = Vec3.MakeVec3(-96.467807, 18.383018, 112.883773), radius = 8.917697, half_height = 17.586991 },
    -- Col1.005
    { pos = Vec3.MakeVec3(-85.453259, 18.383019, 112.883773), radius = 8.917721, half_height = 17.586988 },
    -- Col1.006
    { pos = Vec3.MakeVec3(-74.719876, 18.383019, 112.883773), radius = 8.917713, half_height = 17.586989 },
    -- Col1.007
    { pos = Vec3.MakeVec3(-82.678199, 7.018022, 12.754145), radius = 3.577425, half_height = 7.055171 },
    -- Col1.008
    { pos = Vec3.MakeVec3(-110.237485, 7.018021, 29.958486), radius = 3.577386, half_height = 7.055176 },
    -- Col1.009
    { pos = Vec3.MakeVec3(-56.527005, 22.329258, 90.997308), radius = 3.577357, half_height = 7.055181 },
    -- Col1.010
    { pos = Vec3.MakeVec3(-56.527004, 22.329258, 84.419214), radius = 3.577344, half_height = 7.055182 },
    -- Col1.011
    { pos = Vec3.MakeVec3(-227.479931, 18.569633, 184.579608), radius = 8.917949, half_height = 17.586955 },
    -- Col1.012
    { pos = Vec3.MakeVec3(-288.000669, 18.569621, 134.854622), radius = 8.917495, half_height = 17.587025 }
}

for _, o in ipairs(nivel_objects) do
    table.insert(nivel, {
        components = {
            position = Position.new(o.pos),
            orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
            scale = Scale.new(Vec3.MakeVec3(1,1,1)),
            rigidbody_static = RigidbodyStatic.new(),
            collider_capsule = ColliderCapsule.new(o.radius/2, o.half_height * 0.95),
        }
    })
end
-------------------
-------------------

local waypoints_data = {
    {pos = Vec3.MakeVec3(-54.814308, 11.997778, 33.910110), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/2)},
    {pos = Vec3.MakeVec3(-95.963730, 11.997778, 33.910110), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/2)},
    {pos = Vec3.MakeVec3(-163.719498, 11.997778, 41.634819), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/2)},
    {pos = Vec3.MakeVec3(-233.705383, 14.561553, 41.634819),  ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/2)},
    {pos = Vec3.MakeVec3(-355.910034, 14.561553, 51.594917), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),-pi/8)},
    {pos = Vec3.MakeVec3(-355.910034, 20.477989, 154.728516), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/8)},
    {pos = Vec3.MakeVec3(-252.003723, 27.308178, 164.042831), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/2)},
    {pos = Vec3.MakeVec3(-202.133820, 28.444620, 170.152878), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/2)},
    {pos = Vec3.MakeVec3(-91.653633, 27.399666, 182.018372), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),pi/2)},
    {pos = Vec3.MakeVec3(-14.614249, 27.399666, 159.953384), ori = Quaternion.FromAxisAngle(Vec3.MakeVec3(0, 1, 0),-pi/4)},
    {pos = Vec3.MakeVec3(-14.614249, 27.399666, 92.205360), ori = Quaternion.MakeQuaternionIdentity()}
}

-- WAYPOINTS
-- WAYPOINTS
for i=1, #waypoints_data,1 do
    table.insert(nivel, {
        components = {
            -- world_image_descriptor = WorldImageDescriptor.MakeWorldImageDescriptor("assets/img/"..i..".png"),
            -- rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("assets/3D/planes/planeG.mesh"),
            -- scale = Scale.new(Vec3.MakeVec3(30,30,30)),
            sensor_box = SensorBox.new(Vec3.MakeVec3(240, 160, 5)),
            position = Position.new(waypoints_data[i].pos),
            orientation = Orientation.new(waypoints_data[i].ori),
            scale = Scale.new(Vec3.MakeVec3(1,1,1)),
            waypoint_tag = WaypointTag.new(i);
            rigidbody_static = RigidbodyStatic.new(),
        }
    })
end


local nivel_enemy_starting_positions = {
    -- enemy1
    { pos = Vec3.MakeVec3(-24.897270, 7.686156, 51.927330), orient = Quaternion.MakeQuaternion(0.000000, 0.881523, 0.000000, -0.472141), he = Vec3.MakeVec3(1.000000, 1.000000, 1.000003) },
    -- enemy2
    { pos = Vec3.MakeVec3(-17.311338, 7.686156, 57.157440), orient = Quaternion.MakeQuaternion(0.000000, 0.881523, 0.000000, -0.472141), he = Vec3.MakeVec3(1.000000, 1.000000, 1.000003) },
    -- enemy3
    { pos = Vec3.MakeVec3(-18.569779, 7.686156, 67.010872), orient = Quaternion.MakeQuaternion(0.000000, 0.881523, 0.000000, -0.472141), he = Vec3.MakeVec3(1.000002, 1.000000, 1.000002) },
    -- enemy4
    { pos = Vec3.MakeVec3(-10.423445, 7.686156, 62.207539), orient = Quaternion.MakeQuaternion(0.000000, 0.881523, 0.000000, -0.472141), he = Vec3.MakeVec3(0.999999, 1.000000, 1.000001) },
}

for _, o in ipairs(nivel_enemy_starting_positions) do
    table.insert(nivel, {
        prefab = "assets/prefabs/plane_base.lua",
        components = {
            position = Position.new(o.pos),
            orientation = Orientation.new(o.orient),
            tag_enemy = TagEnemy.new(),
            bounce = Bounce.new(15),
            movement_descriptor_enemy = MovementDescriptorEnemy.new(40, 1, 10, 1)
        }
    })
end

-- player
table.insert(nivel, {        
    prefab = "assets/prefabs/plane_base.lua",
    components = {
        position = Position.new(Vec3.MakeVec3(-24.897270, 7.686156, 61.227093)),
        orientation = Orientation.new(Quaternion.MakeQuaternion(0.000000, 0.881523, 0.000000, -0.472141)),
        tag_player = TagPlayer.new(),
        bounce = Bounce.new(15),
        movement_descriptor_player = MovementDescriptorPlayer.new(
                40, -- linear_acc
                2,  -- angular_acc_x
                2,  -- angular_acc_y
                8,  -- angular_acc_z
                10, -- linear_vel
                1,  -- angular_vel_x
                2  -- angular_vel_z
            )
    }  
})

-- música de fondo
table.insert(nivel,{
    components = {
        speaker_bundle_flat = SpeakerBundleFlat.MakeSpeakerBundleFlat(
            "funk_2.mp3",
            SpeakerFlags.loop,
            0.1
        ),
        speaker_tag = SpeakerTag.new()
    }
})

return nivel;