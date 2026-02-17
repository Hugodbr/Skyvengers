-- script.lua
local entities = {}

print("--- LUA: Generating level data... ---")

-- 1. Define Player entity
table.insert(entities, {
    name = "Player",
    components = {
        Transform.new(0, 5, 0),
        Mesh.new("hero.mesh")
    }
})

-- 2. Procedurally generate random trees
math.randomseed(os.time())

for i = 1, 5 do
    local rx = math.random(-20, 20)
    
    local t = Transform.new()
    t.x = rx
    t.y = 0
    t.rot = math.random(0, 360)

    table.insert(entities, {
        name = "Tree_" .. i,
        components = {
            t,
            Mesh.new("pine.mesh")
        }
    })
end

return entities