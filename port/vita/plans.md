# reG2 for PS Vita: plans

Ideas for later versions.

## GPS

A route along the roads to the point the arrow leads to: the waypoint, the job picked in JOBS, or the job's target.
Drawn on the minimap and on the pause menu's MAP.

To find out first:
- The map's roads: which blocks of the district's `.gmp` are road, and which way the traffic goes on them.
- How the game's own car AI finds its way (its route search), and whether the GPS can use it.
- What the route costs on the Vita: one search when the target changes, not every frame.

## CARPEDIA: done in 1.0.3

CARS in the pause menu (port/src/cars.cpp, pause_modern.cpp). Left for later:
- The maps show the district played only; the other districts' cars are listed with their names.
- Not shown: the police, army and services the game sends (wanted level, fires, ambulances), trains and buses.
- Cars a job's script makes for itself are not listed as found anywhere.
