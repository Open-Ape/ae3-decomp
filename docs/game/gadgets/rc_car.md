# The RC Car

A remote control in the hand and a car on the ground; the program calls it *rcc* or *rccar*. Sources:
[rc_car.h](../../../include/game/gadgets/rc_car.h), [rc_car_entity.h](../../../include/game/gadgets/rc_car_entity.h),
[rc_car.cpp](../../../src/game/gadgets/rc_car.cpp).

| class | what it is |
|---|---|
| `RCCarRemote` | the gadget in the hand. Makes the car and shows the radio waves between its antenna and the car |
| `RCCarEntity` | the car, an object of the game world (the tag `RCCar` is the original name) |
| `RCCarHit` | what the car hits in one frame |
| `RCCarPart`, `RCCarForcePart` | the parts that other objects get when they ask the car for `rccar` or `force` |

## How a car starts

- When the remote control is taken into the hand, if no car is there. Not while the quick choice of a gadget is open, while the gadget
  cannot be seen, and (both probably) while the pause menu is open and in the first quarter of a second after a ride.
- With R3 while the right stick is nearly at rest. A car that is there is replaced without an explosion.
- With the right stick while the quick choice is open and there is no car.

The last two do nothing while the player hides (`ACTION_HIDE`).

The new car appears 4 units in front of the player and 8 up, with 30 units per second forwards; near a wall 5 units before the wall. The
next one can start 50 frames later; this clock runs only while the remote control is in the hand.

Only these 50 frames and the 6 frames after a hit (see below) are frames of 1/60 second in every version. Everything else that is given
per frame is counted in the frames of the game, 60 or (Europe) 50 per second.

## How it drives

It drives while the remote control is in the hand; the first 0.2 seconds it only rolls. The right stick gives the direction in the world:
the car turns there with 960 degrees per second and speeds up, more with the stick further out. While it is more than 8 degrees off its
direction it brakes in each frame (factor 0.4 to 0.8). The stick does not steer while the player hides (`ACTION_HIDE`) and in states
with `STATE_NO_GADGET`; the view through the scope is the exception. With the stick at rest, or the remote control put away, it
loses a quarter of its speed per frame and stops, but stays in the world.

| kind (`rccar_type`) | per frame faster by | greatest speed, units per second |
|---|---|---|
| 0, 1 | 12.6 | 84 |
| 2 | 16 | 115 |
| 3 | 10 | 60 |

These numbers are constants in `RCCarEntity::drive`. The kind (`PlayerStatus::car`) is chosen in the menu (`rcCar_setKind`, which does nothing while a car is in the world) and read when a car is made; the
name of the model ends with the kind plus 1 (`rcc_1`).

In each frame `update` slides the step along walls (a sphere of 1.5 units, 3.48 above the ground), looks for the ground, and slides once
more. In the air the car falls faster by 12 units per second in each frame. On moving ground it goes along: the object is asked for its
matrix `drag`.

## What it does to others, and its end

`interact` runs once per frame. The car touches all objects within 3 units (`Entity::onTouch`), so it presses buttons. While it is driven
it hits everything except the player within 6 units, every 8 frames; the damage is the column `damage1` of the row `rcc` in
`gmechaconfig.exdb`. After a hit it does not obey the stick for 6 frames.

Monkeys ask it for `rccar`: for a car with at least half of its greatest speed they use another distance of sight than for a slower one,
and close by they probably notice it without seeing it. Platforms carry it by its part `force`.

It explodes when something hits it, on ground with the name `water`, and in a dangerous place of the stage (volume kinds 0 to 5: 0 is a
deep fall, 1 water, 2 hot water, 4 lava). The explosion is `rccar_explosion`, for kind 3 `rccar3_explosion`; both are asked for by name,
as rows of `w_explosion.exdb`. The car goes without one when the next car starts, or when the player's clothes and with them the remote
control are deleted. The part `rccar` has a function for it too; no caller was found.

## What surprised us

- The car answers the question for `item_chatcher` with the player's own part: what it touches is collected for the player.
- To put the remote control away does not remove the car.
- In the air the car leans by 10 degrees for each unit that it rises or falls in a frame.
- What it gains and loses in speed is the same number in each frame, so at 50 frames per second the car speeds up, stops and falls
  more slowly.
