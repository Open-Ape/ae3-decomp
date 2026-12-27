# Asking for walls

Sources: [line_hit.h](../../../include/game/game/line_hit.h), [line_hit.cpp](../../../src/game/game/line_hit.cpp).

Whoever wants to know what is in the way makes an object, and its constructor asks: `LineHit hit(from, to, ignored, kind, 0)`; then `hit.found`, `hit.point`,
`hit.normal`, `hit.object`. With a radius the line is as thick as a ball. `NearWalls` collects the polygons that a ball touches.

All questions go to `collisionWorld` (0x00691FD4), an object of the collision area. Every scene with a stage makes it (`collisionWorld_create`) and deletes it. The walls of
the stage stay in it; objects that move add theirs in every frame (`collisionWorld_add`) after `collisionWorld_clear`.

A wall counts only for some kinds of askers: each has a bit for the kinds 0 to 7. Most callers ask with kind 0.

**Surprising.** The questions with a thin line are measured with the timer, on average over 100 of them, but nothing shows the result
(`lineHitProfile`). `SinglePolygon` has no user, and it takes the mask of the kinds itself where all others take the number of a bit.
