# reG2 for PS Vita: plans

Ideas for later versions, not started.

## GPS

A route along the roads to the point the arrow leads to: the waypoint, the job picked in JOBS, or the job's target.
Drawn on the minimap and on the pause menu's MAP.

To find out first:
- The map's roads: which blocks of the district's `.gmp` are road, and which way the traffic goes on them.
- How the game's own car AI finds its way (its route search), and whether the GPS can use it.
- What the route costs on the Vita: one search when the target changes, not every frame.

## CARPEDIA

A page in the pause menu with every car of the city:
- its name and its sprite, as the game draws it;
- the districts it is spawned in, and how often;
- the gangs that drive it;
- the jobs that ask for it.

Some jobs want a particular car, and today you have to look it up on the web.

Read in the code (Car.cpp, gtx_0x106C.cpp, map_0x370.hpp):
- Which cars a district's traffic can have: the `.sty`'s recycle list (`IsCarModelInRecycleList`); no list means all.
- How often each one comes: its `car_info` rating. Below 10 a "bad" car, below 20 "average", below 30 "good", 99
  never in traffic; the last digit is how many times it goes in its class's list (`DistributeCarsByRating`).
- Each part of the map: the zone's `gmp_zone_info` gives the shares of good, bad, police and gang cars, the rest
  average (`SelectTrafficCarModel`). A police car is always model 12; a gang car is the gang's own model, set by the
  district's script.
- Not traffic, still to read: cars parked by the scripts at fixed places, police, army and services sent by the game,
  trains and buses.
- The jobs that want a car: the mission scripts' checks on a car's model (the scripts can be read as for JOBS).
- Names and sprites: the `.gxt` and the `.sty`.
