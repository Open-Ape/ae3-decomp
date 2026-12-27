# The monkeys

About 1,300 functions in 21 original files are only for the monkeys. Ten of these files are whole again in
[`src/game/monkeys/`](../../src/game/monkeys/), the types are in [`include/game/monkeys/`](../../include/game/monkeys/). The others are
still in small sources; [files.tsv](files.tsv) lists them (area `monkeys`).

| File | What is in it |
|---|---|
| [`monkey.cpp`](../../src/game/monkeys/monkey.cpp) | the object: how it is made, what a hit does, what other objects may ask it |
| [`create_action.cpp`](../../src/game/monkeys/create_action.cpp) | makes a process by its name; the monkey that falls in love |
| [`profile.cpp`](../../src/game/monkeys/profile.cpp) | the seven tables; walking along a way; the weapons |
| [`senses.cpp`](../../src/game/monkeys/senses.cpp) | what a monkey sees and hears; strolling, fleeing, searching |
| [`attack.cpp`](../../src/game/monkeys/attack.cpp) | the events: what a monkey can do from time to time, and when |
| [`fire_breath.cpp`](../../src/game/monkeys/fire_breath.cpp) | a monkey that breathes fire |
| [`stun.cpp`](../../src/game/monkeys/stun.cpp) | thrown back, knocked down, dizzy, falling; the plush monkey |
| [`caught.cpp`](../../src/game/monkeys/caught.cpp) | in the net, and held up by the player |
| [`carry_gadget.cpp`](../../src/game/monkeys/carry_gadget.cpp) | the net and the club that the player has lost, and which monkey has them |
| [`monkey_db.cpp`](../../src/game/monkeys/monkey_db.cpp) | the list with names, birthdays and colours of trousers for the menus |

## The life of a monkey

A script of the stage calls `new_ent("Monkey", {...})` with the name of the monkey, up to three path sequences (`seq_init`, `seq_idle`,
`seq_esc`, or `<name>_init` and so on) and the surface on which it can walk. If the savegame says that it is caught already, nothing is made.

`MonkeyEntity` has little of its own. It keeps two things:

- **`monkey::Body`** ([`model.h`](../../include/game/monkeys/model.h)): model, senses, stamina, mentality, mood, what it carries.
- **a tree of processes** ([`process.h`](../../include/game/monkeys/process.h)): what it does. The column `base_process` of its table names
  the first one ("default", "outlaw", "santa", ...). That one starts others (flee, dance, attack), and they start smaller ones, down to
  "play this motion". Each frame goes from the first to the last. A process can ask the one below it to stop soon, or now.

The monkey is gone when its first process ends. It **counts as caught** in the moment in which the player holds it up and its motion
`ape_nrm_getyou` begins (`CapturedProcess`): then its byte in the savegame is set, not yet when the net comes down. 1.4 seconds
later it has vanished.

## What it notices

Everything is in `monkeyprofile.exdb`, one row for each monkey; the numbers here are those that count if a row has no such column.

- Nearer than `vis_abs_dist` (20) it notices the player always.
- It sees a cone, `vis_angle` (120 degrees) wide. How far depends on what the player does: the game sorts all actions into ten steps,
  and `vis_dist0` (hiding) to `vis_dist9` (the loudest) are the distances for them, from 20 to 170. It does not see through walls.
- It hears steps 5 to 9 all around within `alert_dist` (120), but this only makes it suspicious: yellow lamp, and it goes to look.
- An alarm does not give it eyes in the back, except in the stages of Mesal Gear: there it looks all around then. After
  `vis_esc_interval` (3) seconds without sight of the player it goes to look for them; after three searches in vain it calms down.
- The R.C. Car and the genie count like the player. The doubles of the ninja draw it away: it looks at the nearest one.
- **Super Monkey** is noticed like somebody who does not move, whatever they do, as long as there is no alarm. With two special actions
  within 100 they even calm monkeys that are fleeing, and for five seconds after that these monkeys do not look at them.
- If the girl is played, all distances are 0.875 times as long, and monkeys with the letter for charm in `options` fall in love
  instead of running away.

The **lamp** on the helmet shows the mood: blue calm, yellow suspicious, red alarmed or mad.

## What a hit does

Each blow counts once. The table of hits for monkeys can say "ignore" for a kind of hit.

- **Stamina** (10) goes down by the power of the hit if the process takes it. A process can also throw a shot back or let the hit
  pass without effect: a monkey that is thrown down cannot be hit again until it moves on.
- **Mentality** (30) goes down with every hit that does not come from a monkey or an enemy. At 0 the monkey goes **mad** for
  `madness` (12) seconds: then its `mad_event0/1` can happen, and more hits prolong it, up to three times as long. Playing the girl gives it 1.25 times the mentality.
- Both come back with 2 per second (`stamina_recover`, `mentality_recover`).
- With stamina left it is thrown back a little. At 0 it **falls** and stays on the ground, the longer the stronger the hit was; a monkey
  that is mad does not fall. If the player wears a costume, and in the stages of Mesal Gear, it is **dizzy** instead, mad or not:
  1.5 + (0.2 x power)² seconds, at most 8, and after that it is no longer mad.
- Then the gadget that it carried flies away, and until it is over the monkey notices nothing.
- A blow while it attacks counts 1.5 times. In the stages of Mesal Gear bullets count three times.
- When the player strikes at it, a monkey can **parry**: jump aside or over them, or strike back
  ([`parry.h`](../../include/game/monkeys/parry.h)). Whether it can depends on the process that runs.

## What it does by itself

From time to time a monkey has an *event*, a row of `monkeyevent.exdb`: a blow, a shot, a trap. `event_type` names the process,
`action_config` its row in `monkeyattack.exdb`, `monkeyweapon.exdb` or another table
([`event.h`](../../include/game/monkeys/event.h)).

The time until the next one is random between `interval_min` and `interval_max`. It only goes on while the player is between `range_min`
and `range_max` away; when the monkey is mad, `mad_accel` times as fast. Before the first time it also waits for `suspension`. Blows
(`melee` and `berserk`) need sight of the player, shots do not; in the stages of Mesal Gear everything does.

A monkey has up to nine events, in this order: `guard_event` (the player strikes at it), `net_event` and `club_event` (a stolen
gadget is in its hand), `mad_event0/1`, `rhand_event`, `esc_event0` to `2`. If more than one is due, the first one happens.

With most weapons monkeys aim at the place where the player was when they began to aim. A missile gets the player as its target.

## Stolen gadgets

When the net or the club lies on the ground where monkeys can walk, a monkey with the letter for it in `options` runs there and takes it,
but not in the first two seconds of a stage. The game writes down the number of that monkey (`drop_net_monkey`, `drop_clb_monkey`). If the
player leaves the stage and comes back, the same monkey still has the gadget.

## For modders

- The tables are `monkeyprofile`, `monkeymotion`, `monkeyattack`, `monkeyevent`, `monkeyguard`, `monkeyjump` and `monkeyweapon` (`.exdb`).
  [`profile.h`](../../include/game/monkeys/profile.h) has all their columns with units and default values.
- `options` in `monkeyprofile` is a set of letters (`BodyOption` in [`model.h`](../../include/game/monkeys/model.h)): picks up gadgets,
  throws them near or far, can fall in love, does not feel hits, and so on.
- `parry_rate` has no effect: no function of the monkeys reads this column.
- `mgs_diff` is the difficulty of Mesal Gear. If it is not 0, the monkeys notice everything from step 3 on as far as step 8, except in
  the stage `mgs5_c`.
- The colour of the trousers comes from another file, the list of `monkey_db.cpp`, together with the birthday and the four bars. Only the
  book of the monkeys, the monkey camera, the audition and the fortune teller read it. What a monkey can do is in its row of `monkeyprofile`.
- Lengths are in units of the stage (a monkey is about 10 high), times in seconds, speeds in units per second, angles in degrees.

## A monkey that is none

`DummyMonkeyEntity` is a plush monkey that some stages have. It jumps when it is hit, floats on water, or sits on another object. The net
catches it and it vanishes like a real one, but nobody counts it. When the genie dances near it, it dances and sets its trigger: a
stage can wait for that.

## Not understood yet

- Which of the two ways to strike back is the stronger one.
- The steps in which the process "default" chooses between its reactions: they are in `reactions` and `actions`, which are still in
  small sources.
