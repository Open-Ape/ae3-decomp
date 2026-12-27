# The player

Kei and Yumi are one object of the stage, `PlayerEntity`. This page says what it is made of, what happens in a frame, how the
states follow each other, and what the numbers mean. The code is below [src/game/player](../../src/game/player), the declarations
below [include/game/player](../../include/game/player).

Names in quotes (`"Stand"`, `"pl_b_nrm"`) are original: they are texts in the executable. All other names are ours.

## What he is made of

```mermaid
flowchart LR
    E["PlayerEntity<br/>the object in the stage"] --> P["Player<br/>what others talk to"]
    P --> B["PlayerBody<br/>place, speed, ground, controller, counters"]
    P --> T["TopState"] --> C["Costume"] --> A["the action<br/>Stand, Jump, ..."] --> S["a swing<br/>only some actions"]
```

| Object | Size | What it does | Files |
|---|---:|---|---|
| `PlayerEntity` | 0x260 | answers the stage: draws, touches, is hit, gives out its parts by name | `player` |
| `Player` | 0x50 | holds the body and the states; its two parts `"player"` and `"main_player"` are how monkeys, vehicles, demos and menus ask or order something | `states` |
| `PlayerBody` | 0x960 | everything that stays while states come and go; moves him and tests the ground and the walls | `player_body` |
| `PlayerState` | 0x2C and more | what he does now; states lie inside each other | `normal`, `ground`, `jump`, ... |

The costume is a state too, because it decides what the buttons do. A new costume replaces the state `"Costume"`, everything else
replaces the action inside it.

## One frame

The stage calls the three parts for all objects, one after the other.

| Step | Function | What happens |
|---|---|---|
| draw | `Player_preDraw` | the model is placed, then the states add what they draw |
| touch | `Player_interact` | objects that he touches hear about it; the swing of a gadget hits |
| move | `Player_update` | 1. `PlayerBody_beginUpdate` reads the controller and counts the timers down |
| | | 2. `PlayerState_updateAll`: the innermost state acts; it answers 0, or the state that comes next |
| | | 3. `PlayerCostumeState_collide`: he moves; walls, ground and ledges may ask for another state |
| | | 4. `PlayerBody_endUpdate` stores where he is |

After a strong hit everything stands still for a few frames (`hitStopFrames`): then only 1 and 4 run. In slow motion only one of
`slowEvery` frames counts.

## How the states follow each other

```mermaid
stateDiagram-v2
    [*] --> Warpin: comes into a stage
    Warpin --> Stand
    Stand --> Running: left stick
    Running --> Stand: stick let go
    Stand --> LieDown: L3
    LieDown --> Stand: L3 let go
    LieDown --> Somersault: jump button
    Somersault --> Stand
    Stand --> Jump: R1 or R2
    Running --> Jump
    Jump --> Jump: again in the air
    Jump --> HipDrop: L3
    HipDrop --> Stand
    Jump --> Fall: the way down gets long
    Running --> Fall: over an edge
    Fall --> Stand: lands
    Jump --> Stand: lands
    Jump --> Hanging: a ledge in reach
    Stand --> Clear: the stage is done
```

A state does not need to know all that can follow it. It asks `playerState_createFromInput` with a list of what it allows
(`StateRequestFlag`); the answer is the first of these that the player asks for: jump, swing, move, lie down. When nothing is
wanted, `playerState_createResting` chooses: `"Fall"` in the air, `"LieDown"` where he was lying, otherwise `"Stand"`.

A button counts for a few frames after it was pressed, so that he can be asked a moment too early:

| Button | Frames | Asks for |
|---|---:|---|
| R1, R2 | 4 | jump, second jump |
| L3 | 4 | lie down; hip drop in the air |
| circle, cross, square, triangle | 8 | another gadget |
| right stick | 5 | swing |

## On the ground

The states `"Stand"`, `"Running"` and `"LieDown"` are in [ground.cpp](../../src/game/player/ground.cpp). Each is written in steps: one method
for one phase, named after what he does in it.

```mermaid
stateDiagram-v2
    state Running {
        [*] --> sneak: stick below 0.98
        [*] --> speedUp: stick at 0.98 or more
        sneak --> speedUp
        speedUp --> run: the first steps are over
        speedUp --> sneak
        run --> sneak
    }
    state LieDown {
        [*] --> drop
        drop --> lie
        lie --> crawl: left stick
        crawl --> lie
        lie --> hide: R3
        crawl --> hide: R3
        hide --> crawl
        lie --> getUp: L3 let go for 12 frames
    }
```

The numbers come from the settings of the player (`PlayerSettings`, in [settings.h](../../include/game/player/settings.h)); these are the
ones for the normal clothes. He is about 15 units high. Speeds are in units per second.

| What | Value | Setting or place |
|---|---|---|
| running | 77.922 | `runSpeed`; the ninja 106.693, the hero 92.907 with the stick pushed all the way |
| getting faster | by 11.389 in each frame; on slippery ground 15 % of that | `runAccel` |
| the push of the hero | every 28 frames he gets 80 on top, which fades by 10 % per frame | `PlayerRunning::move` |
| sneaking | 0.2 of running | `sneakFactor` |
| crawling | 24.935 | `crawlSpeed` |
| turning | with the stick: 11.34 radians per second, less if it is pushed less; crawling 6.28 | |
| turning the stick by more than 4 degrees per frame | makes him brake after three frames | `PlayerRunning::brakeOnTurns` |
| standing | after 9 to 13 seconds without a button he plays around | `PlayerStand` |
| low step | he climbs 7 up after 8 frames against it | `stepOverTime` |
| ledge | he takes hold of an edge 9 in front of him, 14.5 to 16 above his feet | |

A foot makes its sound at a frame of the motion that stands in a table (`StepTable`); with it the game remembers which foot is in front, and
the next swing begins from there.

## His model

The player, his gadgets, the genie and the radio-controlled car are the same kind of object, `PlayerModel`
([model.h](../../include/game/player/model.h), [model.cpp](../../src/game/player/model.cpp)). It has

- a `ModelNode`: the model with its motions and the matrices of its joints, once against the joint on which each one hangs (the pose) and once
  against the model;
- up to two chains (`ModelChain`): hair, a scarf, a skirt. The links swing behind when he moves and keep clear of the joints of the body.
  Each costume has a table with the numbers of the joints and how stiff each link is;
- up to three joints that turn towards a point, for example the head to what he looks at (`ModelHolder_aimJoints`).

`ModelHolder_runUpdate` moves the motions on. `ModelHolder_runPreDraw` calculates the joints of this moment, lets `ModelPoser` turn the head and swing the
chains, and hands the result to the engine.

A motion is played with `playerMotion_make(name, MotionPart(rate, from, to))` and `play(body, clip, blendFrames, rate)`: the new one is blended
over the old one for some frames.

## In the air

`"Jump"`, `"Fall"`, `"HipDrop"` and `"Somersault"` are in [jump.cpp](../../src/game/player/jump.cpp).

| What | Value | Setting or place |
|---|---|---|
| before the jump | he bends his knees for 7 frames, 5 while he runs, the ninja 3 less | `PlayerJump::begin` |
| speed upwards | 131.868, minus 11.389 in each frame; near the top, below 23.976, only 23 % of that | `jumpPower`, `jumpGravity` |
| height | about 12.4 units, 35 frames; 9.6 if the button is let go early | from the two above |
| speed to the side | up to 47.9: two thirds of 71.928, after 13 frames of running all of it | `jumpSpeed`, `PlayerJump::takeOff` |
| second jump | possible from 9 above the start on the way up to 7 on the way down; 16.6 units more | `jump2BeginHeight`, `jump2EndHeight` |
| hip drop | L3, at least 7.5 above the ground and 6 above water, the left stick pushed less than 0.9 | `PlayerBody_wantsHipDrop` |
| | he turns over for 12 frames (with the club 19), then falls, 24 faster in each frame, at most 360 | `PlayerHipDrop` |
| | a ball of 6 units around his feet hits what it touches; the damage is `damage_hip1` of the costume | |
| somersault | the jump button while he lies; the club hits between frame 24 and 30 of the motion | `PlayerSomersault` |
| landing | a jump button counts again from frame 20 (hip drop) or 48 (somersault) of the motion on | |

A gadget can swing along: with the club or the net in his hand a hip drop and a somersault carry its swing as a state inside of them. If
the player changes the gadget in the middle, that swing ends.

## Hits

`PlayerEntity::onHit` asks the costume (`PlayerCostumeState_onHit`), which only writes the hit down (`PlayerBody::lastHit`). In the next update
`PlayerCostumeState_reactToHit` takes the energy and chooses the state that follows. All of this is in
[damage.cpp](../../src/game/player/damage.cpp).

```mermaid
flowchart TD
    H["a hit"] --> G{"does the ground hurt him?"}
    G -- yes --> S["SpringDamage<br/>jumps up by 65 units"]
    G -- no --> Z{"power 0?"}
    Z -- yes, from the front or with a costume --> ZD["ZeroDamage<br/>is thrown up a little"]
    Z -- yes, from behind --> SL["SlipDown<br/>his feet slip away"]
    Z -- no --> P{"power 20 or more, a kind that is always strong,<br/>or is he in the air?"}
    P -- yes --> HD["HeavyDamage<br/>is thrown back and lies there"]
    P -- no --> LD["LightDamage<br/>stays on his feet"]
    HD -- hit from behind --> PD["PressedDamage<br/>lies flat on his face"]
```

| State | What happens |
|---|---|
| `"LightDamage"` | he is moved 11 units away in half a second, and can do something again from frame 36 of the motion |
| `"HeavyDamage"` | speed upwards 130, 20 to 45 units away in 0.8 seconds; he lies for half a second (0.2 after a weak hit) |
| `"PressedDamage"` | also after a fall of 200 units or more; then he lies for 40 frames |
| `"SpringDamage"` | he stands still for 10 frames and goes up in 1.5 seconds; meanwhile the left stick moves him |
| `"Holding"` | an enemy holds him; shaking the sticks frees him: each change of direction of a stick counts one, each frame half a one |
| `"Die"` | the controls are gone. Without energy he is thrown up once more and stays where he falls; in water he sinks. If he has fallen out of the stage, the camera has numbers of its own |

Nothing hurts him while he still reacts to another hit, while he blinks (1.5 seconds after that), and while a demo or another object has the
controls; his own radio-controlled car never does.

Ground that hurts is a "liquid" with a kind of its own (`LiquidKind`): lava, hot water, icy water and one that hurts like an ordinary hit. The same
list has the places where he falls out of the stage.

## Energy

100 is full: five biscuits of 20.

| What | How much |
|---|---|
| a hit | at most 20, and only down to the next multiple of 20: so each hit costs one biscuit, however strong it is |
| a fall of 200 or more | 10 |
| `"itm_biscuit_normal"` | +20 |
| `"itm_biscuit_large"` | +100 |
| after a hit | he blinks for 1.5 seconds and nothing can hurt him |
| nothing left | with a costume he loses the costume (`"Undress"`), without one a life |

A stage must allow damage for that (bit 0x10 of `PlayerBody::stageFlags`).

A hundred chips are a life, in one kind of stage a thousand (`Player_addChips`).

## How easily monkeys notice him

`PlayerInterface_getVisibility` turns the number of his action into 0 to 9. These are the columns `vis_dist0` to `vis_dist9` of the
table `monkeyprofile.exdb`, which has the distance for each kind of monkey. The actions are numbered in this order, so ten limits
are enough.

| Visibility | Actions | For example |
|---:|---|---|
| 0 | 1 to 6 | hides under his arms |
| 1 | 7 to 9 | lies, floats |
| 2 | 10 to 13 | crawls, swims, hangs at a ledge |
| 3 | 14 to 16 | stands |
| 4 | 17 to 20 | sneaks, pushes something |
| 5 | 21 to 25 | runs, climbs |
| 6 | 26 to 30, and 0 | |
| 7 | 31 to 33 | the pose with a caught monkey |
| 8 | 34 to 42 | jumps, falls, rides |
| 9 | 43 and more | changes the costume |

A splash or a noise can set another value for some frames (`visibility`, `visibilityFrames`).

## The beginning and the end of a stage

`"Warpin"`: he hangs 10 units above his place, not visible. After 20 frames the picture flashes, after 38 the light comes down, after 70 he
is there, after 90 he falls to the ground.

`"Clear"`: he comes down to the ground while the camera moves in from 100 units to 30. Then he is put on the place `"player_clear"` of
the stage (or `"player_default"`), with the net in his hand, and poses; sparks fly every 12 frames. After 4.2 seconds the warp is
announced, at 4.3 seconds the light comes, he jumps, gets thin and long, and is gone.

## The gadget in his hand

The four buttons hold four gadgets (`NormalCostume_chooseGadget`). One press takes the gadget of that button; pressing the same button
again opens the quick select, with which another gadget goes on it. In the water he always has the net for the water. A gadget that a monkey
has knocked out of his hand is marked as lost: until he finds it, its button gives him empty hands.

## What is under his feet

`GroundContact` ([ground_contact.cpp](../../src/game/player/ground_contact.cpp)) looks down once per frame and answers: how high the ground
is, how steep, which kind (it decides the sound of the feet), whether he is in water or in something that hurts, and on which moving object he
stands. That object carries him along.

## The face

Twelve moods, each with a picture for the eyes and one for the mouth (`PlayerFace_update`). In mood 1 he blinks: his eyes stay open for 200 to
300 frames, then they shut and open again in five steps.

## For testing

The developers left two things in the code, both switched off:

- `"DebugMove"`: he flies through the stage while two buttons are held, and gets full energy, all costumes and pellets
  (`PlayerDebugMove`).
- lines for what the player sees and touches (`playerDebug_draw`).
