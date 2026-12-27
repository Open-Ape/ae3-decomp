# How the game reads its files (area `files`)

Sources: [src/game/files](../../src/game/files), headers: [include/game/files](../../include/game/files). (The list of the original source files is
in [files.md](files.md).)

## From the disc to an object

| Step | Who | What it knows |
|---|---|---|
| 5 | `staticFiles`, `stageFiles`, `playerDataBuffer`, `costumeDataBuffer`, `rcCarDataBuffer` ([main_data.h](../../include/game/files/main_data.h)) | Which folders are in memory now. Enters what is inside of the archives, so that models and textures are found by name |
| 4 | `FileReader`, `FileList` ([file_read.h](../../include/game/files/file_read.h)) | Every loaded file, by folder and name; reads one after the other while the game goes on; unpacks files that end in `.sz` |
| 4 | `FileBuffer` ([file_buffer.h](../../include/game/files/file_buffer.h)) | One whole file, the simple way: waits until it is there |
| 3 | `FileSystem` ([file_system.h](../../include/game/files/file_system.h)) | Which device and folder a path belongs to |
| 2 | `FileControl_default` ([file_system.h](../../include/game/files/file_system.h), [file_control.cpp](../../src/game/files/file_control.cpp)) | A ring of commands to the second processor, and 16 places for requests |
| 1 | `file3.irx` on the second processor (IOP), not part of this project | Reads the disc. Where a file is, says the table of contents of the archive ([vfi_archive.h](../../include/game/system/vfi_archive.h)) |

Nearly all files of the game are in one archive on the disc, `DATA.BIN`. It begins with "VFI", a list of hashes (CRC-16 of the whole path), and the records of files and
folders.

## A request

No call waits. `FileSystem_read` and its relatives send a command and write its number to `*request`; the caller asks `FileSystem_wait` (which can also really wait),
takes the result with `FileSystem_getResult` and **has to** give the number back with `FileSystem_release`: there are only 16. Results below 0 are errors.

The second processor answers with an interrupt; from then on the request is marked as done. Files opened for writing are an exception: they are handled at once. The finished game
writes no files this way (saved games go through the library for memory cards).

## The life of a loaded file

1. Someone asks `FileReader_load(fileReader(), path, allocator, later)`. If the file is known already, that is all: the same data for all.
2. Otherwise a `FileData` is entered, state `FILE_DATA_QUEUED`. `FileReader_update`, called in every frame by `game_update`, takes the first one of the queue: size, memory
   from the allocator, reading, unpacking (`gzinf_unpackInPlace`).
3. `FILE_DATA_LOADED`: `FileList` and `FileReader_load` find it, a packed file without its `.sz`.
4. `FileReader_free` or `FileReader_freeDirectory` ends it. Nobody counts the users.

For modders: a file that cannot be read stays at the front of the queue for ever, and nothing behind it is loaded. Of a folder, at most 64 entries are read.

The language is a part of all paths on the disc: `FileReader_setLanguage("us")` makes it read below `debug/us/`. The European disc has one such folder
for each language; what several languages share lies in `uk`
(`uk2` for the demo discs).

## Folders that are in memory

| Object | Folder | When |
|---|---|---|
| `staticFiles` | `/static` | the whole game; loaded again if the game restarts |
| (local) | `/startup` | while the tables are read at the start: `game_loadStaticData` |
| `stageFiles` | `/stage/<name>`, `/minigame/...`, menus | one at a time; the next one can be read ahead into free memory (`stageFiles_preload`) |
| `playerDataBuffer`, `costumeDataBuffer`, `rcCarDataBuffer` | below `/player` | memory of fixed size (0x280000, 0x140000 and 0x19000 bytes), taken once |

For modders: a larger model for a costume has to fit into these fixed sizes, together with everything else in its folder.

## Developers

`game_dataSource` ([region.h](../../include/game/system/region.h)) says where the files are: archive on CD or DVD, the computer of a developer (`host0:`), or the server of the
team (`/nas/saru3/target/`). The code for a cache of files is there as well, but the finished game never sets one.
