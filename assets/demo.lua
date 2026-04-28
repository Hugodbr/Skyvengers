local nivel = {}

-- CONFIGURACIÓN
nivel["Configuracion"] = {
    sky_dome = {
        textura = "assets/img/SNOPI.jpg",
        curvatura = 30.0,
        repeticion = 1.0
    }
}

-- LUZ PRINCIPAL
nivel["LuzPrincipal"] = {
    components = {
        -- tipo 0 (LT_POINT), color blanco, distancia
        light_descriptor = LightDescriptor.new(Vec3.MakeVec3(1,1,1), 1000, LightTypes.point),
        --light = Light.new(0, Vec3.MakeVec3(1.0, 1.0, 1.0), 1000.0),
        position = Position.new(Vec3.MakeVec3(0.0, 50.0, 0.0))
    }
}

-- SUELO GIGANTE
nivel["MapModel"] = {
    components = {
        rendering_entity_descriptor = RenderingEntityDescriptor.MakeRenderingEntityDescriptor("assets/3D/map/map.mesh"),
        -- rendering_entity = RenderingEntity.new("assets/3D/map/map.mesh"),
        
        -- LO BAJAMOS A Y = -2.0 PARA NO ESTAR DENTRO DE ÉL
        position = Position.new(Vec3.MakeVec3(-200.0, -10.0, 200.0)), 
        
        scale = Scale.new(Vec3.MakeVec3(5.0, 5.0, 5.0)),
        orientation = Orientation.new(Quaternion.MakeQuaternionIdentity())
    }
}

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