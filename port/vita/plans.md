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

To find out first:
- The car list, the names and the sprites: the district's `.sty` and the text in the `.gxt`.
- Where cars are spawned and how often: the district's zones and the code that spawns traffic.
- The jobs that want a car: the mission scripts' checks on a car's model.
