# Helpers for the items of a stage

Sources: [chip_helpers.h](../../../include/game/game/chip_helpers.h), [chip_helpers.cpp](../../../src/game/game/chip_helpers.cpp).

Three small functions that the items (chips, biscuits, pellets, one more life, energy) use. The header has the list of their twelve kinds, which the original only
shows in the texts of the labels.

- `chip_drawLabel` draws a colored mark and the name of the kind above an item. It is for testing; an item without a model (pellets) shows it instead.
- `isInWater`: an item that rolls or flies slows its turning down in water.
- `getSurfaceAbove` has no caller.
