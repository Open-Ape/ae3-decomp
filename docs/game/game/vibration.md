# The vibration of the controllers

Sources: [vibration.h](../../../include/game/game/vibration.h), [vibration.cpp](../../../src/game/game/vibration.cpp) and two small files in
[src/game/game/vibration](../../../src/game/game/vibration).

**The waves** come from the file `vibration` (archive `/startup`, XML). `vibration_load` reads it once at the start of the program with a class of its own,
`VibrationReader`. A `Wave` has a name, a time in seconds and two lists of keys: `ActuatorLite` for the light motor, `ActuatorHeavy` for the heavy one. Between two
keys the value goes in a straight line.

**Playing.** `vibration_play(controller, name, stretch, strength)` makes a `Vibration`, which enters itself into the only `VibrationPlayer`. The main loop calls
`vibration_advance` and `vibration_apply` in every frame: the first one moves the time on and deletes what is over, the second one hands the
levels to the controllers (`pads_vibrate`, which keeps the strongest of them). The light motor can only run or stand still: it runs from 0.5 on.
With the option `vibration_flag` off the levels are 0, but the waves run on.

**Who uses it.** Hits, jumps and cars of the vehicles, Mesal Gear Solid, the alarm of the monkeys, and some motions of the player, whose sound files name a wave.

**Left over.** `vibration_hold` (fixed levels for a number of frames) and a debug menu that plays each wave when it is chosen (`vibration_openTestMenu`) have no caller
in the finished game.
