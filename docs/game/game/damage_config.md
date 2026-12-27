# Hits and reactions

Sources: [damage_config.h](../../../include/game/game/damage_config.h), [damage_config.cpp](../../../src/game/game/damage_config.cpp).

The file `damageconfig` (archive `/startup`, XML) says what happens when somebody is hit. It has the kinds of hits (`attr`) and those who can be hit (`recv`); for each
pair of the two it can name a reaction (`res`). `damageConfig_load` reads it once at the start of the program with a class of its own, `DamageConfigReader`.

- An object that can be hit (the player, monkeys, bosses, barrels, breakable things) looks up its `DamageReceiver` by name when it is made: `findDamageReceiver`.
- With every hit it asks `DamageReceiver_getReaction` for the name of the reaction and compares it with the few names it knows.
- `findHitKind` gives the values of the kind itself: whether it can be parried (`guard`), the chance in percent that the player loses the gadget in his hand (`drop`),
  and `down`, how many seconds a monkey lies on the ground after a hit with a power of 10.

**Surprising.** An unknown name is not an error: the first entry of the list is taken in its place. The two lists are found by going through all names, for each hit
anew. There can be 32 kinds of hits at most, and nothing checks it.
