# The data base of the textures

Sources: [texture_db.h](../../../include/game/screen/texture_db.h), [texture_db.cpp](../../../src/game/screen/texture_db.cpp).

`TexDb` knows every texture that is in memory by its name. Whoever loads a package enters its pictures; menus, models and effects ask for a name and get a number, which the renderer understands. There is one object, `getTexDb()` (pointer at 0x006910E0). The class name is from a text of the game.

## The objects

| Class | What it is |
|---|---|
| `TexDb` | what the rest of the game uses: a pointer to the table |
| `TextureTable` | the table: 512 places, the memory for the entries, the map from name to entry |
| `TextureSlot` | one place. The renderer reads this array itself: name, picture, palette. The place is the number of the texture |
| `TextureEntry` | one texture that was entered: its name, the file it came from, and the values for the renderer (`GsTexture`, `GsPalette`) |

## How a texture lives

1. `TexDb_initialize` makes the table at the start of the game and gives the array to the renderer.
2. A loader calls `TexDb_add` with a name and a TIM2 file in memory. The pixels are **not** copied, so the file has to stay in memory.
3. `TexDb_findText` or `TexDb_find` returns the number, -1 without such a texture. `TexDb_bindModel` writes the numbers into the materials of a model.
4. `TexDb_remove` or `TexDb_removeAt`, with the address of the file, before the file is freed.

Two more ways to make a texture take the picture from one that exists already: `TexDb_addWithPalette` with the palette of another file (files of type `cl2`, whose key `pictname` names the picture), and `TexDb_addWithColors` with an array of colors, which the animations of palettes change while the game runs.

## The same name twice

The second file with a name does not get a place of its own. It waits in a chain behind the first one, or goes before it if `inFront` is set, and all have the same number. When the first one is removed, the next one takes over. This is why `TexDb_remove` wants to know the file; with 0 it removes all of that name.

## The screen as a texture

Three names begin with a dot and stand for buffers in the video memory:

| Name | Number | Buffer |
|---|---:|---|
| `.disp` | 0x800 | the picture on the television |
| `.draw` | 0x801 | the picture that is being drawn |
| `.z` | 0x802 | the depth buffer |

`TexDb_writeScreenTexture` writes the registers for them. Every other name that begins with a dot is not found.

## What is surprising

- `TexDb::createTM2`, which makes an empty picture, allocates only 16 bytes, because `+` binds more tightly than `?`. It writes its header of 64 bytes beyond the end of the block. The only use found is `freeAll`, whose pixels are never written.
- `TexDb_getFormat` always returns 0, because the loader keeps the format in another field (`GsTexture::formatBits`). So `TexDb_getPages` counts every texture as one of 32 bits. Its only user, `DrawList_addTextureGroup`, does nothing with the sum.
- `freeAll` is a texture as large as the whole part of the video memory for textures (0xB0 or 0x80 pages), and nothing is sent for it. Four effects over the whole screen (`pauseMenu_filterPicture`, `overlay_blurFar`, `overlay_blurNear`, `drawIndexedPicture`) name it as their texture. Then all other textures have to leave the video memory, and the effect draws its own pictures there.
- The file of `freeAll` is freed at once; the address stays in the entry, but nothing reads it.
- When all 512 places are taken, the new texture gets the number -1 and overwrites the 16 bytes in front of the array.
- `TexDb_hideNames` gives all textures the name `meganeika`, so that nothing finds them, and `TexDb_restoreNames` undoes it. No caller was found.
- `TexDb_visitNames` is called at three places, compares every name with `***empty***` and does nothing with the answer: probably the rest of a list for the developers.
- A font for the developers (`dbgfont`) would take the first four places, one for each of its palettes (`TextureSlot::paletteNumber`), but the game passes no file for it. The texture `fontcache` (TIM2 file at 0x00650CA0) does not exist in the Japanese version.
