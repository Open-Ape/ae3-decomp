# The sticks

Sources: [stick_input.h](../../../include/game/game/stick_input.h), [stick_input.cpp](../../../src/game/game/stick_input.cpp),
[Stick_updateDirection.cpp](../../../src/game/game/stick_input/Stick_updateDirection.cpp), [vector_math.h](../../../include/game/game/vector_math.h).

The controllers are read once per frame into `pads_states` ([PadInput](../../../include/game/screen/pad_input.h)). What the player needs of the sticks is made
from it here: `stickInputs` (0x00649730) holds one `StickInput` for each controller, with one `Stick` for the left and one for the right stick.

**When.** Every scene in which something is steered (stages, vehicles, Mesal Gear, the small games) calls `stickInputs_initialize` at its beginning and
`stickInputs_update` in every frame. `stickInputs_finish` is empty.

**What a `Stick` knows**

- `direction` and `length`: where it points and how far. `worldDirection` is the same turned with the camera, flat on the ground.
- `turned`: it points more than 90 degrees away from where it pointed at the last turn. `turns` counts turns that follow each other within half a
  second: four of them with the right stick start the whirl of the Stun Club.
- `changed` and `changes`: the same, but the first push and letting go count too.

**Two helpers** stand in the same file: `ButtonPair` (two buttons pressed within a few frames of each other) and `StruggleCounter` (the player is held
and shakes free: each time a stick is thrown to the other side counts one, and each second counts thirty anyway).

**Numbers.** All are constants in the program: a stick counts as pushed from 0.5 on, the turns are forgotten after 0.5 seconds.
