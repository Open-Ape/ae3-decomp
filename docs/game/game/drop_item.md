# What enemies and boxes leave behind

Sources: [drop_item.h](../../../include/game/game/drop_item.h), [drop_item.cpp](../../../src/game/game/drop_item.cpp).

`dropItems(position, amount, table, 0)` is called when an enemy or a box breaks. It takes a row of the file `dropitemprof.exdb` and rolls up to three times:

| What | When | How it is chosen |
|---|---|---|
| chips | always | one of five sets by weight; a set is two kinds of chips with a count for each |
| energy for costumes | the player has a costume | the row by how full the energy is (in fifths), then nothing, small or large energy by weight; 1 to 10 small ones |
| biscuits | the player's energy is within the ranges of the table | the row by the energy, then nothing, a number of small biscuits, or a large one by weight |

The chips are at most the number of the table (`DROP_SOME`) or exactly that number (`DROP_ALL`). The items fly away from the player; after that they belong to
[chip_items](chip_items.md).

Each kind of enemy and box has the number of its row (`table_12`). In the time attack all use the one row `timeattack_0`. A number without a row gets the first one.

**To change what falls** needs no code: all weights and counts are in the file.

**Left in the game: a test.** `dropTest_openMenu` opens a debug menu that rolls once or ten times per frame while a button is held, and counts the results in
`dropTally`. Nobody calls it, and the two functions that perhaps showed the counters are empty.
