# How the game works

Filled in as code is understood. So far:

- [memory-map.md](memory-map.md): where the game code, the open-source libraries and the Sony SDK libraries are in the
  executable
- [files.md](files.md): the 486 source files that the game was made of, as far as they can be told apart, in 27 areas
- [collision.md](collision.md), [camera.md](camera.md), [effects.md](effects.md): how these three areas work
- [classes.md](classes.md): the 205 classes of the game objects and 103 of their states, with their functions
- [game.md](game.md): stages, scenes, what the player has, items, hits (index of the area `game`)
- [screen.md](screen.md): the picture, and what menus are made of (index of the area `screen`)
- [parts.md](parts.md): what `query` returns, the parts of an object that other objects use
- [player.md](player.md): the player: what they are made of, what happens in a frame, their states
- [gadgets.md](gadgets.md): the gadgets, from the net to the Sky Flyer, with a page for each
- [costumes.md](costumes.md): the seven costumes: what each can do, and where the numbers come from
- [monkeys.md](monkeys.md): the life of a monkey, what it notices, what it can do, how it is caught
- [bosses.md](bosses.md): how a boss fight works, and what each boss does
- [scripts.md](scripts.md): the Lua scripts of the stages: when they run, what they can call, orders and flags
- [text.md](text.md): how a text gets from its file to the screen, with the tags and the fonts of the languages
- [enemies.md](enemies.md): how the enemies are made, their states, settings and movement
- [cpp-classes.md](cpp-classes.md): C++ class names found in its strings, and functions named from their own signatures
- [menus.md](menus.md): how the menus are built, from the start to the first stage, all settings, the saved game
- [models.md](models.md): models, scenes, puppets, animation, shadows: what is drawn and how it moves
- [system.md](system.md): start of the program, memory, maps from names to objects, handles, variables, what the
  developers left
- [file_access.md](file_access.md): how files are read, from the disc to the objects of a stage

How the PAL and the Japanese version differ from the NTSC-U one is described in
[docs/build/versions.md](../build/versions.md#what-differs-in-the-pal-version).
