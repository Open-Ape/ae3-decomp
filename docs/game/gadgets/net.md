# Monkey Net

Sources: [net.cpp](../../../src/game/gadgets/net.cpp), [net.h](../../../include/game/gadgets/net.h),
[NetCatch_playSwing.cpp](../../../src/game/gadgets/net/NetCatch_playSwing.cpp).

`Net` is the thing in the hand, there is one (`theNet`). Its handle is a spring with two joints (`jnt_shaft1`, `jnt_shaft2`): moving it
and what is in it bend it, and it swings back. The bag grows when a monkey is in it and shrinks back by 8 % of the difference per
frame.

A push of the right stick makes one of three states (`net_createSwing`), and that one makes a `NetCatch` as its inner state, which plays
the motion and does everything else:

| State | When | Looks how far | Angle to each side | Up and down | Net is down after |
|---|---|---:|---:|---:|---:|
| `NetStanding` | on the ground | 25 | 45 degrees | 15 | 6 frames |
| `NetJumping` | in the air | 20 | 45 degrees | 25 | 6 frames |
| `NetLying` | lying down | 22 | 50 degrees | 15 | 10 frames |

In stages whose name begins with `boss` or `specter` all three look 30 units far. The middle is the player's chest, a frame is 1/60 second.
**These numbers are constants in `beginSwing` of each class; no table has them.**

- *In a row.* Pushing the stick again during a `NetStanding` makes the next swing, in turns straight down and from the side.
- *Held.* The first swing waits at frame 18 of its motion while the stick is pushed; one in the air at frame 33. If the player lands with
  the stick pushed (more than 0.9), a `NetStanding` goes on. If the net was down already (from frame 8 of the motion on), that one only
  holds it down: it looks for nobody and catches nothing.

**When is a monkey caught?** `NetCatch` goes through phases; the names of the phases are ours, the class it is derived from,
`CatchAction`, has the original name `Getyou`.

1. *Approach.* At the first frame it looks for one monkey. Nobody there: nothing can be caught any more. Somebody there: which motion the
   player makes depends on where (`CatchKind`), and the player is drawn towards that monkey. When the net is down, it tests whether that
   monkey is still in reach (no new one is looked for); if so, the strike follows.
2. *Strike.* At `decideFrame` of the motion the monkey is **caught**, unless it breaks free (`Target::breaksFree`: a value of the monkey is
   below its limit). In the normal clothes and outside of the stage `zero_a`, a monkey that will break free sometimes gets the rank
   `RANK_ESCAPES`, by chance (`CatchAction_stepBeginStrike`): then it looks like the catch of the last monkey until it is gone.
3. *Success.* The world stops, the camera flies around the player from a random side. The net is 1.25 times as big, in boss stages 1.4, 2 or
   3 times (`stage_getCatchScale`, by the name of the stage).
4. *Release.* The player slides back; after a catch in the air the player is thrown up. After half a second it is over.
5. Or *failure*: the player stumbles towards the place where the monkey was, says so, and the camera looks from
   15 units above, or from about the height of the player if the monkey got away at the last moment (`RANK_ESCAPES`).

What surprised us: a swing that has nobody in reach at its first frame cannot catch anybody any more, wherever the net comes down. And slow
motion does not mean success: the last monkey of a stage and one that gets away at the last moment have it both.
