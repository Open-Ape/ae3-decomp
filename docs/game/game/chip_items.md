# The small items of a stage

Sources: [chip_items.h](../../../include/game/game/chip_items.h), [chip_items.cpp](../../../src/game/game/chip_items.cpp),
[ChipItem_update.cpp](../../../src/game/game/chip_items/ChipItem_update.cpp).

Chips, biscuits, one more life and energy for a change of clothes: everything that is taken by touching it. An item is no object of its own. One object for the whole
area, `ChipItemManagerEntity`, has room for 64 of them, moves and draws them and enters a ball for each, whose number is the number of the item.

**Where they come from.** The placeholders `item` of the stage make one when the area begins, those with the name `after_generate` later
(`chipItems_placeGenerated`). What was taken is remembered in the values of the area; of those only one more life, biscuits and 100 chips stay away for good.
Enemies and boxes drop theirs with `chipItems_drop`: they fly, bounce, come to rest, blink, and vanish after 7 seconds. Never more than 32 of these exist
at once; the rest of a drop is lost.

**Combos.** Five chips with less than 2 seconds between them, and all chips of the area become one step better (1 to 5, 5 to 10) as long as the player goes on; after
ten chips once more. Five times energy does the same with energy. An item that the combo has changed turns back when its time is over. The sound `SysChipCombo` comes at the second and
at the fifth chip.

**The genie.** While the genie of the magician shakes the ground, items near it jump, and at the end each becomes the next better kind.

**Signs.** Where a chip of 5 or 10 or energy was taken, a number or a word floats up and flies off to the upper left (`ChipSigns`, layer 20).

**For changing things.** The kinds are in `chipKind_fromText` (the words of the stage files), their models in `ChipItem_makeModel`, effects and sounds in `effectOf` and
`soundOf`, the times in `DROPPED_SECONDS` and `COMBO_SECONDS`.

**Surprising.** Pellets have no model; an item of that kind shows only its label for testing. `ammo_normal` is missing in the list of words, and an unknown word gives a chip.
100 chips look like 10. An upgrade would turn a biscuit into a large one and pellets into the next kind.
