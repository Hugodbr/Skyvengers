-- script.lua
local entities = {}

print("--- LUA: Generating level data... ---")

-- 1. Define Player entity
table.insert(entities, {
    name = "Player",
    components = {
        { type = "Transform", x = 0, y = 5, rot = 0 },
        { type = "Mesh", id = "hero.mesh" }
    }
})

-- 2. Procedurally generate random trees
math.randomseed(os.time())

for i = 1, 5 do
    local rx = math.random(-20, 20)
    -- Random rotation between 0 and 360 degrees
    local r_rot = math.random(0, 360) 

    table.insert(entities, {
        name = "Tree_" .. i,
        components = {
            { type = "Transform", x = rx, y = 0, rot = r_rot },
            { type = "Mesh", id = "pine.mesh" }
        }
    })
end

print("--- LUA: Generated " .. #entities .. " entities. ---")

-- Return the data table to the host application (C++)
return entities