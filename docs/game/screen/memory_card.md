# The memory card, functions for scripts, places on models

Sources: [memory_card.h](../../../include/game/screen/memory_card.h), [memory_card.cpp](../../../src/game/screen/memory_card.cpp).

Three helpers that have nothing to do with each other stand in this file.

**The memory card.** `MemoryCard` does one request at a time and looks at the card while there is none. There is one object for the whole game, `D_00771530`. The saved games (`McAccess`) and the films of the players use it. Port and slot are the variables `memoryCard_port` and `memoryCard_slot`, both 0.

**Script functions.** A script function that is an object (`ScriptFunction`) is found by `script_bind` through its name, which Lua keeps with the function. They are registered at the start by `objectCreate_registerScriptFunctions` (six) and `flags_registerScriptFunctions`. `LuaTable` reads arguments given as a table with keys.

**Places on models.** A `Locator` is a named matrix on a joint of a model. They come from the model file (shapes of kind 3, `ShapeFiles_applyNumberTo`). Vehicles and other objects ask for them by name with `LocatorSet_find` and `LocatorSet_getMatrix`, for smoke, shots and the like.

**Surprising.** A script function whose name is taken already is neither registered nor freed.
