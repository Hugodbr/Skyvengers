local level = {};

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
            waypoint_tag = WaypointTag.new();
        }
    })
end


return level;