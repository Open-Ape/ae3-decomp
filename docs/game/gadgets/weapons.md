# Weapons: shots, traps, waves and blasts

A weapon is an object of its own in the world. Whoever fires it calls [`Bullet_create`, `Missile_create`, `Grenade_create`,
`ThrownStone_create`](../../../src/game/gadgets/weapons.cpp) and forgets it. Enemies, bosses and things of the stage do that, and
some weapons of the player's costumes and the slingshot as well. The classes are in
[shots.h](../../../include/game/gadgets/weapons/shots.h), what all weapons share in
[common.h](../../../include/game/gadgets/weapons/common.h).

## The tables

Each class has a table: `w_bullet.exdb`, `w_missile.exdb`, `w_grenade.exdb`, `w_stone.exdb`. The second argument of the create
function is the name of the row. The row decides nearly everything: model, effects (`eff_...`) and sounds (`se_...`) for the
launch, the flight, a hit, a wall and the end of the time, damage, radius, speed and scale. An empty name means none. The structs
`BulletParams`, `MissileParams`, `GrenadeParams` and `StoneParams` have the names of the columns.

Some columns exist but this code does not use them: `animation` of all but the bullet, `se_trail` of the bullet, `se_collide` and
`se_fuse` of the grenade, `se_destroy` of the stone.

## A life

Per frame, as for every object: `preDraw` puts model and shadow to the present place and enters the shape that others can hit (a
bullet has none); `interact` looks for objects at the present place and hits them; `update` moves the weapon on and tests its way
for walls. So a wall is found in `update`, and what follows from it (effect, sound, end) comes in the next `interact`; only the
stone bounces at once. The one who fired is never hit, except by a grenade.

| | flight | hits | can be hit | ends |
|---|---|---|---|---|
| `Bullet` | straight on | everything on its place, or on its whole way if it flies further than its radius in a frame; `pierce`: it flies on through what it hits, without effect, sound or report | no | hit, wall, `life` |
| `Missile` | steers to a target with `vector_accel`; the start is up to `launch_random` degrees off | only monkeys, enemies, bosses, the player and gimmicks | yes, if `sensor_radius` is not 0 | hit, wall, being hit, a random time between `life_min` and `life_max` |
| `Grenade` | an arc: `peak_height` units up in `peak_time` seconds, then down to the target; bounces with `reflection` | nothing in flight; the explosion hits all within `damage_radius` | yes: it is gone without an explosion | `life` |
| `ThrownStone` | falls with `gravity`; the attribute decides the kind of throw | everything, until it has bounced off a wall or an object | yes: it bounces off, and can still hit others | hit, the fourth bounce (the second or third if it hardly goes up after it, the first if `reflection` is 0), `life` |

- A target can throw a **bullet** back (`onHit` returns 3). It then flies off for 0.2 seconds, 45 to 90 degrees beside the way it
  came, and hits no object any more.
- A **missile** does not fly to its target but to a point that follows the target with `guide_vel` units per second. While this
  point is further than `guide_close` from the target (measured level), it goes to `guide_voffs` units above the target, so the
  missile comes from above. When the target is gone the missile dives to a fixed point 1000 units below the middle of the stage.
  `vector_accel` is added to the velocity in every frame, not per second: the European version with its 50 frames steers less.
- A **grenade** blinks red ten times per second in its last half second and shakes the picture (`quake`). The effect of the fuse
  follows the place `mark_fuse` on the model. Slower than 5 units per second after a bounce, it stays where it is.
- The column `Attribute` of a **stone** has up to three Japanese letters: "turn" (the model looks where it flies; without it the
  stone spins), "vertical" (thrown up high, comes down at the target) and "straight" (no falling). From the second bounce on the
  stone blinks, and with every bounce its time is set to one second, even if it had more.

## Who wants to know what happens

`query("weapon")` gives a [`WeaponLink`](../../../include/game/gadgets/weapons/common.h): the kind of the weapon, its row, the last
event and the object it hit. The first query makes a copy of the row that belongs to this one weapon, and the asker may change the
numbers in it. Nobody in the game was found who does: the slingshot reads the speed of its bullet there, `enemy_isHurtBy` the name
of the row. `weapon_setListener` sets the one object that gets the events at once: time over, wall, object hit, was hit.

Not every weapon tells everything:

| | time over | wall | object hit | was hit |
|---|---|---|---|---|
| `Bullet` | yes | yes | yes, not with `pierce` | - |
| `Missile` | yes | yes | yes | yes |
| `Grenade` | no | no | yes, once for each object in the explosion | yes |
| `ThrownStone` | yes | only in the field `event` of the link, not to the listener | yes | yes |
| `BananaTrap` | no | no | no | no |
| `Paralyzer` | no | no | yes, when it holds the player | - |
| `ReturnBullet` | yes | no | yes | as "time over", and only when the hit ends it |

## For modders

- The numbers are in the tables; no code has to be changed for another speed, damage or model.
- The column `yow` of the bullet means yaw: the model turns around its own upward axis, in radians per second, not around the
  direction of the flight.
- In the mini game "Mesal Gear Solid" a bullet that strikes a wall makes a noise that the guards can hear.

## Traps, waves and blasts

Sources: [traps.h](../../../include/game/gadgets/weapons/traps.h). The class names are the original ones. All five are objects of
their own (`Entity`, kind `ENTITY_SHOT`) that somebody makes with `..._create` and then forgets.

| class | table | what it is |
|---|---|---|
| `ShockWave` | `w_shockwave.exdb` | a flat ring that grows evenly from `startScale` to `endScale` in `lifeTime` seconds and hits who touches it, but not who also touches the hole |
| `BananaTrap` | `w_bananaTrap.exdb` | a banana skin that is thrown, falls, and waits on the ground for the player |
| `Paralyzer` | `w_Paralyzer.exdb` | a beam of four hearts that stops the player |
| `ReturnBullet` | `w_returnbullet.exdb` | a shot that follows its target; whoever hits it throws it back |
| `Exploade` | `w_explosion.exdb` | a blast: a sphere that grows from `radius_min` to `radius_max` in `lifeTime` seconds |

`BananaTrap`, `Paralyzer` and `ReturnBullet` answer to the part "weapon" with a `WeaponLink`. The first time somebody asks, the
object gets its own copy of the row of the table, so its numbers can be changed for this one shot. `ShockWave` and `Exploade`
have no such link.

### ShockWave

Each frame it enters two flat shapes, number 0 for the hole and number 1 for the whole ring. The game tells it who touches them
(`onTouch`); `interact` hits everybody who touches the ring but not the hole and then empties both lists. `endInnerRate` and
`startInnerRate` are the radius of the hole divided by the outer radius: 1 is a line, 0 a full disc. Every hit gets a new serial, so
somebody who stays in the ring is hit again in every frame.

### BananaTrap

1. **Falls.** Speed, height and direction of the throw are random: `VelHMin` to `VelHMax` forwards, `VelVMin` to `VelVMax` upwards, up
   to `VelHYaw` radians to either side. It bounces off everything steeper than about 53 degrees and loses 40 % of its speed there.
2. **Waits.** The player who comes nearer than `collision_radius` is hit with a power of 0. If the hit counts, the skin plays its
   motion.
3. **Slips.** When the motion has come to its end the skin goes.

It lives for `life` seconds (0.1 more or less) and blinks in the second half of that time.

### Paralyzer

The beam gets longer with `velocity` up to `dist`. The four hearts start one after the other, each a quarter of the flight time
later, and each is seen for `life` seconds, but no farther than `dist`. A heart grows for one second and is down to nothing again after
two. If the beam (radius `scale`) touches the player, it asks the player's part "player" to hold the player (the action "Holding").
The player then collects 30 points per second and one more for certain inputs of the controller, and is free with `releasePoint`
points: about one second for the default of 32, never for 0. Nobody else is held, and a player who is held already or cannot be hurt
just now is left alone.

### ReturnBullet

It gets faster by `Accel` and turns towards its target until the target is too far to the side (`traceAngle`, a cosine). The turn per
frame is about `traceRate` radians times the sine of the angle to the target, so the better it aims the less it turns. It flies
until it hits something, strikes a wall or `life` is over. It passes through other weapons (`ENTITY_SHOT`) without hitting them.

A hit while it flies to the player throws it back: along the ground away from the player who struck it, or into the direction of the
hit of anybody else. Its speed is multiplied by `ReturnSpeedRate`. If there is an object within `SerchLength` and `SerchAngle` (a cosine)
in front of it, it follows the nearest one and its time begins again. If there is none, its time goes on and the player stays its
target, which it loses as soon as the player is too far to the side. The one who threw it back is then the one it does not hit. A hit while it
flies to anybody else ends it, without an effect. The one who sent it cannot hit it. The last eight hits are kept (`HitHistory`),
so that one blow counts once.

### Exploade

In each frame it hits everything in its sphere, with one serial for the whole blast. If a wall is between the blast and an object (tested 3
units higher), then what is within 2 units of that place on the wall is hit instead. With `angle` above -0.8 it hits only what
lies within this cosine around its direction.

### What surprised us

- Many columns are read into the row but never used: `animation`, `eff_mark`, `eff_miss`, `model` and `se_mark` of banana and
  paralyzer (the names `ape_weapon_makibanana_b` and `ape_weapon_heart_b` stand in the code), `eff_trail` and `se_trail` of the
  banana, `cycle` and `collision_radius` of the paralyzer, `animation`, `se_trail`, `traceDistance` and `traceTime` of the return
  bullet, `wallcheck` of the explosion (walls always stop it).
- The return bullet moves twice per frame, before and after its test for walls, so it is twice as fast as `velocity` says.
- It mixes up its two effects: the constructor puts `eff_reflect` and `eff_trail2_a` into the same field, so the first is lost, and in three places it
  tests the second effect but then moves or ends the first one.
- The banana skin has a second way to come to rest, when its speed after a bounce is below 0. That can never happen.
- The hearts of the paralyzer are made from places and sizes that are not set yet; the first update sets both. If preDraw
  comes first, they are at an undefined place for that one frame.
