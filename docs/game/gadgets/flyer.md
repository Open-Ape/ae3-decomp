# The Sky Flyer

A propeller on a stick; the program calls it *fly* or *tmb* (tonbo, dragonfly). Moving the right stick to and fro (or round and round) spins it, and
it lifts the player to a fixed height above the take-off. From there the player sinks slowly and can be steered with the left
stick. Sources: [flyer.h](../../../include/game/gadgets/flyer.h), [flyer.cpp](../../../src/game/gadgets/flyer.cpp).

| class | what it is |
|---|---|
| `Flyer` | the gadget in the hand. Turns and stretches the bone `jnt_prop2`, keeps the effect at the propeller |
| `FlyerAction` | the state of the player for the whole flight (original name) |
| `FlyerRising`, `FlyerFalling` | the two halves of the flight, inner states of `FlyerAction` (original names). Each has a small object that moves the camera |
| `FlyerHit` | what the propeller hits in one frame |

## The flight

`flyer_createAction` is asked while the flyer is in the hand. It begins the flight on the ground when the right stick is moved
more than 0.7, in the air after three turns of the stick. A "turn" (`rightTurns`) is a change to the
other side; the turns are forgotten half a second after the last one, even if the stick is held. A player who lies cannot fly.

1. **Wind up** (only on the ground). The player brakes and spins the propeller. The 4th turn lifts off. The motion gets
   slower the longer the last turn is over.
2. **Rise.** For 12 frames (9 when the flight began in the air) the player floats up with 12 units per second, then
   `FlyerRising` takes over: 36 units per second at the start, 4.8 more in each frame. Near the greatest height, 52 units
   above the take-off, each frame takes 18 % of the speed away. The rise ends when the player has nearly stopped or strikes a
   ceiling. In this phase the propeller hits everything within 6 units of a point 20 units above the player's place; the
   whole flight counts as one swing.
3. **Fall.** `FlyerFalling` lets the player sink with at most 24 units per second. The greatest speed along the ground depends
   on the start: 52.7 from the ground, 39.6 from a jump, 30 in all other cases.

The flight ends when the turns of the stick are forgotten, when the flyer is put away, with a drop (L3), or when the player
takes hold of something. The landing is not in this file: the player's own code ends the state then. The flyer
carries about 180 units from the take-off: in the last eighth of the way (from 157.5 units on) the speed is multiplied by less
and less in each frame, by 0.3 at the end and beyond.

The flyer lifts only once per jump. Used again before the player has landed it goes straight to the fall. The same happens to a
player who has already fallen more than 3 units below the take-off.

## Numbers

| from | what |
|---|---|
| player settings (`playerSettings`, `flyerPower` to `flyerHeight2`, names `tmb...`) | speeds, height and range, see `PlayerSettings` in [settings.h](../../../include/game/player/settings.h) |
| `gmechaconfig.exdb`, row `gm_b_fly` or `gm_g_fly` (without it `gm_default`), column `damage1` | damage of the propeller |
| constants in the program | times, the 24 units per second of the fall, the propeller: 2 degrees per frame faster up to 30, 0.8 slower; size 0.3 in the wind-up, 0.4 at the lift-off, then 1 |

The camera goes to a distance of 40 units. In the fall, once there are 35 units of air below the player, it goes up and
looks down; its height is 100 units for each second of the fall, 50 at most.

## What surprised us

- `tmb.Rgrv .Y` (`flyerRiseGravity`) is a gravity below zero: it makes the player faster on the way up.
- The settings have the name `tmb.max  .hi` twice: 52 (`flyerHeight`) is the height, 180 (`flyerHeight2`) the distance
  along the ground.
- Below 60 units the propeller blows wind along the ground (`fx_pl_com_fly_hover`), the more the nearer.
