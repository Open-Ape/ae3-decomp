# The Dash Hoop

Sources: [hoop.h](../../../include/game/gadgets/hoop.h), [hoop.cpp](../../../src/game/gadgets/hoop.cpp), [what it does every frame](../../../src/game/gadgets/hoop/Hoop_onUpdate.cpp), [how a run begins](../../../src/game/gadgets/hoop/run/HoopDash_begin.cpp).

Gadget number 4, `hop`: a ring around the player's waist. Turning the right stick fills it with energy, and with a full hoop the player runs up to 120 units per second. Whom the runner touches is hit.

**The hoop itself** (`Hoop`) is made with the other gadgets when the normal clothes are put on (`Hoop_create`); `theHoop` points to it. It does not hang in the hand but around the waist (`Hoop::attach`): it turns more and more slowly, tilts by a spring when the waist goes up or down, floats a little while it is empty and leans to where the right stick points. A full one is 1.5 times as wide. It is empty again whenever it is taken, put away or made invisible (`Hoop::stop`).

**Filling it.** `StickMeter` counts the quarter turns of the right stick: each time it points more than 90 degrees away from where it pointed at the last count, and that within a third of a second. (Pushing it straight to the other side in one frame does not count.) `hoop_createAction` updates it every frame. At 4 of them, about one whole turn (`hoopChargeLevels`), `Hoop::onUpdate` fills the hoop: `updatesLeft` becomes `fullUpdates`, there is a flash (`fx_pl_com_hoop1`), a glow (`fx_pl_com_hoop2`) and the sound `GmcHoopReady_LP`. The hoop cannot be filled while the player lies, or for half a second after it has run empty.

**Running empty.** A full hoop loses one update per frame, whether the player runs or not. First, however, there are 2.5 seconds (`extraUpdates`) that are used up in place of that as long as the player goes on turning the stick. If the controls are taken away from the player (`PlayerBody::controlled`), for a scene, the hoop ends in the same frame.

**What the player does.** The usual state of the player calls `hoop_createAction` every frame. Both names are the original ones.

| state | when | what |
|---|---|---|
| `HoopCharge` | the hoop is empty, the player stands idle, the right stick is pushed | spins the hoop. The motion `hop_w_roll` does not run by itself: it is set to the place that fits the direction of the stick. Ends 20 frames after the stick was let go, or by walking, jumping, lying down |
| `HoopDash` | the hoop is full, on the ground, not lying | the run |

`HoopDash` has these phases:

1. `begin`: with the left stick at 0.9 or more `beginRun` follows, else `beginWait`.
2. `beginWait`, `wait`: the player stands until the left stick is pushed half of the way.
3. `beginRun`: motion `run_s` on the spot and the sound `GmcHoopDash_LP`. After 15 frames comes the speed.
4. `run`: motion `hop_w_dash`. The player runs to where the left stick points and leans into curves, the picture rolls with it. Ends when the hoop is empty, or by jumping or lying down.

While the player runs, `HoopDash::hit` looks in every frame for something to hit, with three spheres of 3 units that turn around the player 7 units away. The same enemy can be hit again after 8 updates. Every hit throws the player back by 30 units (`HoopHit::onHit`). A wall that is steeper than 70 degrees throws the player back, too, and takes 0.58 seconds of the hoop, but never its last update. Without the left stick the player slows down and hits nobody.

**The numbers** are in the settings of the player (`PlayerSettings` in [settings.h](../../../include/game/player/settings.h), table `playerSettingTable`), in units and seconds:

| setting | field | default | use |
|---|---|---|---|
| `hop.speed.XZ`, `hop.accel.XZ` | `hoopSpeed`, `hoopAccel` | 119.88, 11.988 | speed of the run, and how much faster per frame |
| `hop.max  .time` | `hoopTime` | 2.5 | how long a full hoop lasts. Read when the hoop is made, not when it is filled |
| `hop.ext  .time` | `hoopExtraTime` | 2.5 | `extraUpdates` |
| `hop.disab.time` | `hoopDisabledTime` | 0.5 | pause after it has run empty |
| `hop.pnlty.time` | `hoopPenaltyTime` | 0.583333 | what a wall costs |

The power of a hit is `damage1` in the row `gm_b_hop` or `gm_g_hop` (by who is played; without it `gm_default`) of `gmechaconfig.exdb`; `damage2` is not used.

**Surprises.** However a `HoopDash` ends, `Hoop::stop` is called: a run that is broken off by a jump leaves an empty hoop. Stages have dash zones (`RangeSwitchEntity` in the state `dashzone`, `State_dashzone_onTouch`): they mark the player's part `iZone` (`PlayerZone`) when they are touched, and the run then fills the hoop up again (`HoopDash::refill`). In the Japanese version the hoop also follows the stick while the stick does not move the player (`STATE_NO_GADGET`).
