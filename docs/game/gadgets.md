# The gadgets

What the player holds in the hand: the hands themselves, Stun Club, Monkey Net, Monkey Radar, Dash Hoop, Slingback Shooter, RC Car
and Sky Flyer. The game calls them *gmecha* in its save data. Sources: [src/game/gadgets/](../../src/game/gadgets/), headers:
[include/game/gadgets/](../../include/game/gadgets/).

## How they are built

Every gadget has two sides.

- **The thing in the hand** is an object of a class below `Gadget` ([gadget.h](../../include/game/gadgets/gadget.h)): its model, how it
  is held, how it swings and springs up. It mostly decides nothing; the radar looks for its target
  itself, and the hoop counts its energy.
- **What the player does with it** is a `PlayerState` ([states.h](../../include/game/player/states.h)): an object that is asked once
  per frame which state comes next (0: stay). A state can have an inner one (`PlayerState::inner`), which is asked
  first. Some original names of states end in "Action" (`FlyerAction`, `SlingAction`). `PlayerBody::action` is something else: a
  number (`PlayerAction`) that tells others what the player is doing.

| Number | Gadget | Short name | Class | Maker |
|---:|---|---|---|---|
| 0 | none, the hands | `hnd` | `Hands` | `Hands_create` |
| 1 | Stun Club | `clb` | `Club` | `Club_create` |
| 2 | Monkey Net | `net` | `Net` | `Net_create` |
| 3 | Monkey Radar | `rad` | `Radar` | `Radar_create` |
| 4 | Dash Hoop | `hop` | `Hoop` | `Hoop_create` |
| 5 | Slingback Shooter | `slg` | `Slingshot` | `Slingshot_create` |
| 6 | RC Car | `rcc` | `RCCarRemote` | `RCCarRemote_create` |
| 7 | Sky Flyer | `fly` | `Flyer` | `Flyer_create` |
| 11 | in the water | `wjt` | not in this area | `WaterNet_create` |
| 13 | weapon of a costume | | not in this area | |

8 to 10 (`boo`, `wgn`, `mag`) have a name and are never made. The short name is part of the names of models and motions
(`gm_b_net`, `jp1_s_net`).

**Life.** The normal clothes make all gadgets at once, also those the player does not own yet (`NormalCostume_construct_base`,
`NormalCostume_construct`), and delete them when a costume is put on. One of them is in the hand (`PlayerCostume::gadget`).
Taking it calls `onSelect`, putting it away `onDeselect`. Only the one in the hand is drawn (`preDraw`, which calls `attach`) and updated (`update`, which calls `onUpdate`).

**Buttons.** No gadget has a fixed button. The saved status (`PlayerStatus::buttons`, `playerStatus`) holds one gadget number for each
of circle, cross, square and triangle; a new game has the net on cross and nothing on the others. Pressing a button only *takes* the
gadget. It is *used* with the **right stick**: a push beyond half its way within the last 5 frames is a swing
(`PlayerBody_hasInput(player, INPUT_SWING)`). The radar, the hoop and the flyer look at how far the stick is pushed or how often it is
turned; the RC Car is steered with it. Pressing the button of the gadget that is in the hand already opens the quick choice, which
puts another gadget on this button.

**Numbers.** Damage and times of some gadgets come from tables of the disc; they are named below. All others are constants in the code.

## One page for each

| Page | What it is about |
|---|---|
| [hands](gadgets/hands.md) | no gadget: swings that hit nothing |
| [club](gadgets/club.md) | the Stun Club, and the base class of all gadgets |
| [net](gadgets/net.md) | the Monkey Net: when a monkey counts as caught |
| [radar](gadgets/radar.md) | the Monkey Radar: how it chooses its target |
| [hoop](gadgets/hoop.md) | the Dash Hoop |
| [slingshot](gadgets/slingshot.md) | the Slingback Shooter |
| [rc_car](gadgets/rc_car.md) | the RC Car and its remote control |
| [flyer](gadgets/flyer.md) | the Sky Flyer |
| [weapons](gadgets/weapons.md) | bullets, bombs and traps that others use |
