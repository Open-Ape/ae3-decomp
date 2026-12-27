# Collision

How the game finds out what touches what: which wall stops a step, whom the net catches, where a monkey can walk, when the
player stands in lava. The sources are in `src/game/collision/`, the types and what each function does in
`include/game/collision/`.

| I want to know | ask | header |
|---|---|---|
| what a line or a moving sphere hits in the stage | `WallHit` | [stage_walls.h](../../include/game/collision/stage_walls.h) |
| all triangles of the stage around a point | `WallContacts` | the same |
| which objects a point, sphere, line or path touches | `ShapesAtPoint`, `ShapesAtSphere`, `ShapesOnLine`, `ShapesOnPath` | [object_shapes.h](../../include/game/collision/object_shapes.h) |
| whether a place is water, lava, spikes | `attrVolumes_find` | [volume_kinds.h](../../include/game/collision/volume_kinds.h) |
| where a creature can walk | `NavGraph` | [nav_graph.h](../../include/game/collision/nav_graph.h) |

## The detector

`CollisionDetector` (original name, [collision_detector.h](../../include/game/collision/collision_detector.h)) is a list of shapes
with a tree of boxes over it. There are three, and each lives as long as a stage:

| Object | Address | Contains |
|---|---|---|
| `theCollisionDetector` | 0x0064AE00 | the shapes of all objects of the game world |
| `collisionWorld` | 0x00691FD4 | the walls and floors: pieces of the stage, and objects that carry walls |
| the detector in `attrVolumes` | 0x006490C0 | boxes and cylinders with water, lava and so on |

The first two are made anew in every frame: clear, one add for each shape (the objects do that in `preDraw`), build. Then, until the
next clear, everybody can search (`interact` and `update`). The third only changes when a basin fills or empties.

A search first asks the tree of boxes (`AABBTree`, [aabb_tree.h](../../include/game/collision/aabb_tree.h)) for candidates and then
tests each candidate itself. The four kinds of shapes are sphere, box, cylinder and mesh of triangles.

### The tree of boxes

`AABBTree_build` hangs all boxes into one list below the root, divides it at the middle of the longest axis, and then each half again.
If all boxes lie on one side, they are dealt out by turns. Below a depth of 16 a list stays undivided. The debug view shows all boxes
green, the selected one red and its halves blue; TRIANGLE switches the walk through the tree on, the arrow keys move.

## Walls

A wall is a triangle of a mesh whose node has the name `coll_wall`. The flags of its first corner hold two things:

- **who passes through** (`WallUser`): one bit each for object, eyesight, weapon, bullet, camera, enemy and vehicle. A search says as
  whom it asks. The words are those of a debug menu (table 0x006EF530).
- **the row of `wallattr.exdb`** (`getWallAttribute`): what the wall is made of. `WallHit_getFlags` makes bits of its Japanese letters
  (`WallFlag`): cliff, fall down, slippery, and walls along which the ninja costume can run.

`WallHit` also says which object entered the wall, so a moving platform can be told from the ground.

## Shapes of objects

An object enters its shapes with a number of its own (100, 101, ...) and with the uses for which they are there (`ShapeUse`): `touch`,
`drag`, `damage` (blows reach it), `getyou` (the net catches it), `solid`. A blow is a search with `SHAPE_DAMAGE`, and the object that
was found gets `onHit` with the number of the shape.

Most objects do not do that by hand: their model has a `ShapeSet`, whose shapes move with the bones. The sets come from the files
`chx` (XML) and `chb` (binary), which [shapes.h](../../include/game/collision/shapes.h) describes: `sensor` is a shape with its uses,
`mark` a point with a name at which effects and gadgets are attached. The words of the uses above are the attributes in these files.
Whoever wants to change what can be hit changes them.

## Attribute volumes

Places in the file of the stage whose name begins with `vol` are boxes or cylinders with an effect on whoever is inside (`VolumeKind`):
fall (fallen out of the stage), water, hotwater, icewater, lava, spike. A volume with an unknown word counts as water. An
`AttrVolSwitchEntity` adds volumes whose surface rises and falls. `AttrVolume::top` is the height of the surface.

## Where monkeys and enemies can walk

`NavGraph` (original name) is a mesh of triangles on the ground. A stage has up to three (`navGraphs`, 0x00647B80): one for monkeys
(`nav_monkey.nav`), one for enemies (`nav_enemy.nav`) and one more (`nav_extra0.nav`).

- `NavTriangle` has three corners and up to three neighbours. A neighbour shares an edge or is reached along a line of points
  (`NavRoute`). A triangle can have the name of an area, by which enemies are told where to stay.
- A creature keeps its triangle. For each step `NavTriangle_contains` says whether it is still inside; if not, `NavTriangle_walk` or
  `NavTriangle_walkInside` go over the edges to the end of the step or to the border of the mesh. `NavGraph_findTriangle` finds the
  first triangle by a grid over the stage.
- All of this looks at the ground plan; the height only counts when several triangles lie one above the other.
- `NavRange`: places of the stage whose name begins with `navrange` are boxes that name monkeys. The triangles in them are the range
  of these monkeys, and their search for a way does not leave it.
- The settings `my:show_navigation` and `my:check_navigation` draw the meshes, or the triangles that do not lie on the ground.

## Files

| Source | What |
|---|---|
| `collision_detector.cpp` | the detector, its shapes, the exact tests, the geometries by name |
| `aabb_tree.cpp` | the tree of boxes; at its beginning `Pulse`, a beating value for bones and colors, which has nothing to do with it |
| `stage_walls.cpp` | the walls of the stage |
| `object_shapes.cpp` | the shapes of the objects and of the models |
| `shapes.cpp` | reads the files with the shapes |
| `volume_kinds.cpp` | the attribute volumes |
| `nav_graph.cpp` | the meshes for walking |

## Surprises

- The search in the tree goes through an undivided list only up to the first box that it does not touch; boxes behind it would be
  missed. This needs very many boxes close together.
- Nothing checks whether a detector is full.
- `WallContacts` takes an object to be ignored and does not look at it.
- `NavTriangle_continueWalk` takes the height from the wrong edge where a walk ends at the border of the mesh.
- A way that runs exactly through a corner can lead back to its first triangle. The callers then try again a random step beside it, up
  to 100 times.
- `stageWalls_getTimesText` measures how long the searches with a line take; nothing shows the text in the released game.
