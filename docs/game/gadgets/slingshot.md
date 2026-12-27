# The Slingback Shooter

Sources: [slingshot.h](../../../include/game/gadgets/slingshot.h), [slingshot.cpp](../../../src/game/gadgets/slingshot.cpp),
[camera.h](../../../include/game/gadgets/camera.h)

The slingshot (gadget 5, model `gm_b_slg` or `gm_g_slg`) is aimed through the player's own eyes. The left stick looks around, the
right stick pulls the band, and letting it go shoots. There are three kinds of ammunition.

## The objects

| class | what it is | made | ends |
|---|---|---|---|
| `Slingshot` | the model in the hand, and two lists of enemies: those marked for homing shots, and the one that the camera helps to aim at. There is one, `theSlingshot` | with the player's normal clothes (`Slingshot_create`), also when the player does not own it yet | with the clothes |
| `SlingAction` (original name) | the state in which the player has pushed the right stick: the player stops. It lasts one step and is followed by the scope in the same frame | `slingshot_createAction` | at once |
| `ScopeView` (original name) | the state for the view through the player's eyes. It has a camera of its own | by `SlingAction`, or with L2 (`ScopeView_create`) | see below |
| `BulletEntity_sling_bomb` | goes along with a bomb and lets it explode | `ScopeView::shoot` | when the bomb has hit something |

L2 opens the scope with every gadget except the radar (`player_wantsScope`), and in the costumes too. The player has to stand, walk,
run, lie or crawl; in all other cases the buzzer sounds (in a vehicle not always: with its state 0 nothing happens at all). Without the slingshot in the hand the view is only for looking around, and
the right stick zooms (field of view 20 to 60 degrees).

## In the scope (`ScopeView::look`, `ScopeView::updateSlingshot`)

| input | what happens |
|---|---|
| left stick | looks around. When it comes to rest and an enemy is near the middle, the camera turns to it (`Slingshot::updateAimHelp`) |
| right stick | pulls the band; let go after 5 updates or more it shoots |
| right stick, slowly back | no shot, if the stick went back in 10 updates or more and was not pushed further in between |
| R3 | the next kind of ammunition; without the slingshot it ends the view |
| L3 held | the player crouches: the eyes go from 14.6 to 4.9 units over the ground |
| circle, cross, square, triangle, L1, L2, R1 or R2, or 10 seconds without input | ends the view, but not in the first 15 updates |

The view also ends when another camera takes over, or when the slingshot is not in the hand any more. After a shot the band can be
pulled again after 25 frames of 1/60 second. The picture goes to the scope and back in 0.17 seconds.

## The ammunition

| `AmmoKind` | name of the shot | what it does |
|---|---|---|
| `AMMO_STONE` | `sling_normal`, with the second hero `sling_normal_g` | a stone (`ThrownStone`), never runs out |
| `AMMO_BOMB` | `sling_bomb` | flies straight on and explodes where it hits (`sling_explosion`) |
| `AMMO_HOMING` | `sling_homing`, `sling_homing_nolock` | three shots at once for one piece of ammunition: missiles to the marked enemies, the rest straight on or 20 degrees to the side |

Every shot starts 4.9 units in front of the eye and 1 unit below it. Kind, number and the most that fits (9 of each at the start) are
in `PlayerStatus`: `pellet`, `pellets` and `pelletsMax` (saved as `ammo_type`, `ammo_count`, `ammo_max`). If the chosen kind has run out, letting go shoots a stone and stones
are chosen from then on.

**Homing shots.** While the band is pulled, the best enemy within 350 units and 3 degrees of the middle of the picture is
marked in every frame; near ones are better. If it is marked already nothing happens, so the player has to move the view to the next
one. Three can be marked. A fourth one takes the place of the third. Changing to or from this ammunition, going back slowly and leaving the
view remove all marks.

## Numbers

Angles, times and distances are constants in the program. Damage, speed and size of the shots are in the tables of the shots, under
the names above (`w_stone.exdb`, `w_bullet.exdb`, `w_missile.exdb`, `w_explosion.exdb`; the values in them were not looked at).

## What surprised us

- The function that sends the missiles (`HomingList_launchShots`) keeps three places for those that are on their way. If the one in the first
  place is still flying at the next shot, no new missile starts at all: the ammunition is used up, and only the straight shots for
  the enemies that were *not* marked fly. This is read from the code, not tried in the game.
- R3 also chooses kinds of which the player has nothing.
- Looking around with L2 and any other gadget is the same state as aiming with the slingshot; it asks in every frame whether the
  slingshot is there.
- In the Japanese version the player's normal camera rests while the scope is open; in the others it goes on following.
