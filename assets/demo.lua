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
        camera_descriptor = CameraDescriptor.new(90, 0.1, 10000.0),
    }
})

-- SUELO GIGANTE
table.insert(nivel,  {
    components = {
        rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("assets/3D/map/map.mesh"),
        -- rendering_entity = RenderingEntity.new("assets/3D/map/map.mesh"),
        
        -- LO BAJAMOS A Y = -2.0 PARA NO ESTAR DENTRO DE ÉL
        position = map_base_pos, 
        
        scale = Scale.new(Vec3.MakeVec3(map_scale, map_scale, map_scale)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity())
    }
})

--Center
table.insert(nivel,  {
    components = {
        position = Position.new(Vec3.MakeVec3(collider_offset.x, collider_offset.y, collider_offset.z-(178*collider_scale))),
        collider_box = ColliderBox.new(Vec3.MakeVec3(collider_scale*32, collider_scale*32, collider_scale*68)),
        rigidbody_static = RigidbodyStatic.new(),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1))
    }
})
-- Center border up
table.insert(nivel, {
    components = {
        position = Position.new(Vec3.MakeVec3(collider_offset.x, collider_offset.y, collider_offset.z-(collider_scale*116))),
        collider_capsule = ColliderCapsule.new(collider_scale*16, collider_scale*40),
        rigidbody_static = RigidbodyStatic.new(),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1))
    }
})
--Center Border down
table.insert(nivel,  {
    components = {
        position = Position.new(Vec3.MakeVec3(collider_offset.x, collider_offset.y, collider_offset.z-(collider_scale*224))),
        collider_capsule = ColliderCapsule.new(collider_scale*16, collider_scale*40),
        rigidbody_static = RigidbodyStatic.new(),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
        scale = Scale.new(Vec3.MakeVec3(1,1,1))
    }
})

--L & R Walls
for mult=-1,1,2 do
    table.insert(nivel, {
        components = {
            position = Position.new(Vec3.MakeVec3(collider_offset.x + (mult*(collider_scale*72)),collider_offset.y+(collider_scale*17),collider_offset.z-(collider_scale*178))),
            collider_box = ColliderBox.new(Vec3.MakeVec3(collider_scale*16, collider_scale*16, collider_scale*142)),
            rigidbody_static = RigidbodyStatic.new(),
            orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
            scale = Scale.new(Vec3.MakeVec3(1,1,1))
        }
    })
end

local cilinder_list = {
    Vec3.MakeVec3(-55,16,-81),
    Vec3.MakeVec3(-43,16,-66),
    Vec3.MakeVec3(-30,16,-57),
    Vec3.MakeVec3(-11,16,-51),
    Vec3.MakeVec3(-11,16,-307),
    Vec3.MakeVec3(-30,16,-300),
    Vec3.MakeVec3(-43,16,-291),
    Vec3.MakeVec3(-55,16,-277)
}
--Border exterior colliders
for i=1,#cilinder_list do
    for x=-1,1,2 do
    table.insert(nivel,  {
        components = {
            position = Position.new(Vec3.MakeVec3(collider_offset.x+(x*(collider_scale*cilinder_list[i].x)),collider_offset.y+(collider_scale*cilinder_list[i].y),collider_offset.z+(collider_scale*cilinder_list[i].z))),
            collider_capsule = ColliderCapsule.new(collider_scale*16, collider_scale*40),
            rigidbody_static = RigidbodyStatic.new(),
            orientation = Orientation.new(Quaternion.MakeQuaternionIdentity()),
            scale = Scale.new(Vec3.MakeVec3(1,1,1))
        }
    })
    end
end

-- player
table.insert(nivel, {        
    prefab = "assets/prefabs/plane_base.lua",
    components = {
        tag_player = TagPlayer.new();  
    }  
})

-- Se colocan a izquierda y derecha del player
local enemy_list = {
    Vec3.MakeVec3(-20 , 0, 0),
    Vec3.MakeVec3(-10 , 0, 0),
    Vec3.MakeVec3(10 , 0, 0),
    Vec3.MakeVec3(20 , 0, 0),
}

for i=1,#enemy_list do
    table.insert(nivel, {
        prefab = "assets/prefabs/plane_base.lua",
        components = {};
    })
end


return nivel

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