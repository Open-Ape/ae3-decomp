# The scripts of the stages

Each area of a stage has a Lua script (Lua 5.0). It builds the area: it puts the player, the monkeys, doors, buttons and cameras
into the world and tells them how they depend on each other. **It runs once, when the area is loaded, and is gone before the
first field of play.** Whatever happens later is done by the objects it made.

The demos that are played with the models of the game have scripts of their own, with other functions: see
[Demos](#the-scripts-of-the-demos).

## From the file to the running area

[`area_setUp`](../../src/m2c/0020/area_setUp.c) prepares an area and calls
[`area_runSetupScripts`](../../src/cpp/0020/area_runSetupScripts.cpp), which does everything about the script:

1. It opens a Lua state and gives it the functions below. No standard library is opened: no `string`, no `math`.
2. It loads every file with the ending `luc` in the folder of the area.
3. The global `script_description` has to be `"area script 0.2"`. Then it calls `setupArea({ spawn_tag = ... })`. The tag is the
   place where the player appears: `player_spawn_tag` of the area's table, or `player_default`.
4. It closes the Lua state.

Without a script, or with another version, the area gets nothing but a player at the origin
([`area_createPlayerAtOrigin`](../../src/cpp/no_sibcall/area_createPlayerAtOrigin.cpp)). Mistakes in a script are not reported: nobody looks at the text
that `lua_pcall` leaves.

## The two sets of functions

**Directly in the state** ([`script_registerFunctions`](../../src/cpp/0021/script_registerFunctions.cpp)): `new_ent`, `c_order`, `c_ctrl`, `c_which`,
`print`, `tester`, `get_capture_flag`, `get_game_round`, `get_random`, `get_sex_distinction`, `enlarge_se_range`,
`set_shadow_clip_far`, `tweak_playinfo`, `set_scene_eff`, `fog_param`, `light_param`, `spring_param`, `lua_param`. Each is a C
function that takes its arguments from the stack of the state.

**As objects of the class `ScriptFunction`**
([script_function.h](../../include/game/scripts/script_function.h)): a name and a virtual method `call`. The program makes them
once at its start and keeps them in a table (`scriptFunctions`). For each new state
[`scriptFunctions_addTo`](../../src/game/screen/memory_card.cpp) registers [`script_bind`](../../src/game/screen/memory_card.cpp) once for
every object, with the name as upvalue; `script_bind` finds the object by that name and calls it. A new function therefore needs
a class and `ScriptFunction_register`, nothing else.

| Made in | Functions |
|---|---|
| [`objectCreate_registerScriptFunctions`](../../src/m2c/0021/objectCreate_registerScriptFunctions.c) | `createFeatureLauncher`, `createWarpGateLauncher`, `createTutorialExit` ([screen_launcher.h](../../include/game/scripts/screen_launcher.h)), `createMGSGenerator`, `LocaleInfo_getID`, `BindTester` |
| [trap_functions.cpp](../../src/game/scripts/trap_functions.cpp) | the flags (below), `get_costume_possess`, `get_costume_possess_ninja`, `is_survival_mode` |

## new_ent

`new_ent(class, { settings } [, order])` makes one object.
[`script_new_ent`](../../src/cpp/0021/lua_object_create_0021.cpp) compares the class with about 90 names, one after the other.
For most of them there is a function `script_new_ent_<Class>` that reads the settings into a struct and calls
`<Class>Entity_create`: the texts in it are the original names of the fields
(example: [`script_new_ent_Button`](../../src/cpp/0021/script_new_ent_Button.cpp)).

- Nearly all have `name` (others find the object by it), `model_name` and `tag_name`: a place of the stage. If there is no such
  place it is the one called `_origin` ([`script_findPlacement`](../../src/cpp/0020/script_findPlacement.cpp)).
- A setting that is missing gets the start value of the class or 0; one that is misspelt is ignored without a word.
- `flg_save = true` and `gflg_save = true` (buttons, breakable boxes): the object asks a table whether it is already pressed or
  broken, under its own `name`. The first is the table of the area, the second that of the whole game.

## Orders

As the script is gone during play, it leaves lists of orders behind. `c_ctrl`, `c_which` and `c_order` do nothing at once: each
returns an order, an object with the virtual methods `start`, `run` (called in each field; true when the order is done),
destructor and deleting destructor. The last argument of `new_ent` takes it:

```lua
-- an invented example: whenever the button is on, wait a second and open the gate for two seconds
new_ent("Controller", { name = "gate_control" }, c_order(-1,
    c_ctrl("trig_wait",   { name = "button_a", flag = true }),
    c_ctrl("wait",        { time = 1 }),
    c_ctrl("trig_access", { name = "gate_a", set_flag = true }),
    c_ctrl("wait",        { time = 2 }),
    c_ctrl("trig_access", { name = "gate_a", set_flag = false })))
```

- `c_order(times, order, ...)`: up to 32 orders, one after the other, so many times; below 0 for ever
  ([`OrderSequence_run`](../../src/m2c_fno_cse_skip_blocks/005D/OrderSequence_run.c)). An order that is done at once lets the next one
  run in the same field. An endless list needs one that waits, or it never comes back.
- `c_which(trigger, a, b)`: when its turn comes it looks at the trigger once and runs one of the two: the second if it is on.
- `c_ctrl(command, { ... })`: a single order ([`script_c_ctrl`](../../src/m2c/0021/script_c_ctrl.c)).

| Command | What it does |
|---|---|
| `wait` | waits `time` seconds (1 without it) |
| `trig_wait` | waits until the trigger `name` is as `flag` says (true without it) |
| `trig_access` | sets the trigger `name` to `set_flag`, then waits `delay` fields |
| `monkey_cap_wait` | waits until the monkey `name` is caught |
| `onDamage` | waits until the object `entity_name` is hit |
| `message`, `message_b`, `message_wait` | sends a message to the object `target_name`; waits for one |
| `value` | moves a value of the object `entity_name`: [value_interface.h](../../include/game/scripts/value_interface.h) |
| `anim_replay`, `anim_roller_play` | plays a motion of the object that has the order, by the clock or by a roller handle |
| `se`, `se_stop`, `add_entity_se`, `kick_entity_se` | sounds |
| `quake`, `weapon_spawn` | a shaking picture; a missile, grenade, shot or banana trap from one place to another |
| `mgs_signal_alert` | the alarm in "Mesal Gear" |
| `print` | a text for the debug console, at most 30 letters |
| `path_replay`, `kick_entity_effect` | nothing: see below |

`Collidable`, `Platform`, `Breath` and `AttrVolSwitch` take an order too. **ControllerEntity**
([header](../../include/game/entity/ControllerEntity.h), [update](../../src/m2c/005D/ControllerEntity_update.c)) is the one
without a model: a trigger, a value that `value` can move, a pipe for messages and the order. It runs the order in every field
and does not care whether it is done.

## Flags

A flag is a number under a name ([trap_functions.h](../../include/game/scripts/trap_functions.h)). There are three kinds of
tables, and the script reads them while it builds the area: that is how a door stays open.

| Functions | Table | Lasts |
|---|---|---|
| `gw_set_flag`, `gw_get_flag`, `gw_get_string` | `getGameValues` | the whole game; it is saved |
| `lw_set_flag`, `lw_get_flag`, `stage_var_get_int` | `getStageValues` | until a stage begins |
| `area_set_flag`, `area_get_flag` | `getAreaValues` | the same, but each area of the stage has a table of its own |

`gw_set_flag` can only set a flag; the other two take a second argument, true or false. Entering an area sets `enter_<area>` in
the table of the game ([`playStatus_enterArea`](../../src/game/game/play_status.cpp)).

## What a script cannot do itself

The end of a stage, the way to another area and the pause for a demo are commands that objects give:
[stage_commands.h](../../include/game/scripts/stage_commands.h).

## The scripts of the demos

A demo brings its script in its own data. It knows twelve functions, among them `create_object`, `push_all_lights` and
`set_player_weapon`, and none of those above. Its state stays open as long as the demo runs, but only `demo_init` and `demo_end`
are called. [demo_script.h](../../include/game/scripts/demo_script.h) lists the functions,
[mot_stream.h](../../include/game/scripts/mot_stream.h) tells how a demo works.

## Surprises

- `c_ctrl("path_replay")` and `c_ctrl("kick_entity_effect")` read their settings and make an order whose `start` is empty and
  whose `run` only says "done".
- `enlarge_se_range` takes no notice of its argument: it always sets 2000.
- `tweak_playinfo` knows one text, `costume_knight`.
- `tester` returns nothing and does nothing; `BindTester` reads three settings and drops them.
- The table for `setupArea` is built from a list of pairs, and the number of pairs is given to Lua as the number of arguments.
  That is right only because there is exactly one pair.
- Holding four buttons (bits `0x6C00`) while an area is loaded skips the script; only the player is there
  ([`area_isSetupSkipHeld`](../../src/m2c/0020/area_isSetupSkipHeld.c)). It does not work when `game_buildKind` is 2.
