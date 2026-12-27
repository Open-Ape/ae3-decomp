#ifndef MC_ACCESS_H
#define MC_ACCESS_H

/* The class that reads and writes the saved games of the memory card, for C and C++. The name McAccess is from the
   game's own debug texts "void <unnamed>::McAccess::initialize()" (McAccess_initialize) and
   "bool <unnamed>::McAccess::decodeData(int)" (McAccess_decodeData). The names of the members are inferred. In the game the
   class is in a nameless namespace, for which the compiler makes up symbols; so its functions have plain names
   here.

   McAccess_readAtStart and McAccess_readForMenu start to read the card, the menu (MemoryCardMenu_update) starts to save and to load, and
   McAccess_update does one step of this in each frame. */

#include "common.h"

#ifdef __cplusplus
typedef bool McFlag;
#else
typedef _Bool McFlag;
#endif

enum {
    MC_READ,          /* read all saved games for the menu */
    MC_READ_AT_START, /* the same when the game starts */
    MC_SAVE,
    MC_LOAD
};

/* The steps, in the order in which McAccess_update handles them. */
enum {
    MC_IDLE,
    MC_LIST_FILES,
    MC_CHECK_FILES,
    MC_WRITE_ICON,
    MC_TRANSFER, /* read or write one saved game after the other */
    MC_WRITE_ICON_SYS,
    MC_LOADED, /* there is nothing to do but to tell the menu: all saved games have been read before */
    MC_SAVED,
    MC_CHECK_SAVES /* replace damaged saved games by empty ones */
};

enum { MC_SLOTS = 6, SAVE_MAGIC = 0x334753 /* "SG3" */ };

/* A file in the list that the memory card library gives. */
typedef struct CardTime { u8 bytes[8]; } CardTime;
typedef struct CardFile {
    CardTime created, modified;
    s32 size;
    u8 pad14[12];
    char name[32];
} CardFile;

/* A saved game as it is on the card. The data is the player's state and the table of named values, compressed. */
typedef struct SaveData {
    u32 checksum; /* of everything behind it */
    u32 magic;
    s32 used, size;
    u8 data[0x27F0];

#ifdef __cplusplus
    bool valid() const { return magic == SAVE_MAGIC && used; }
#endif
} SaveData;

typedef struct SaveSlot {
    SaveData *save;
    u8 present, loaded;
    u8 dirty; /* has to be written with the next save */
    u64 modified;
} SaveSlot;

struct GZDeflator; /* compressed data: the address and the size */

typedef struct McAccess {
    s32 operation, step;
    s32 unknown08;
    s32 index;        /* number of the chosen saved game */
    CardFile *files;  /* the list of the files on the card; null before initialize() */
    CardFile *chosen; /* the file of the chosen saved game, or null */
    s32 fileCount;
    void *iconSys; /* the two files that the console's own menu shows for the saved games: address and size */
    s32 iconSysSize;
    void *icon;
    s32 iconSize;
    struct GZDeflator *backup; /* the state of the game when the menu was opened. It is what gets saved. */
    u8 *work;                  /* room for that state, 0x10000 bytes */
    McFlag *loaded, *saved;    /* set when a game was loaded or saved */
    u8 resume;                 /* stageCommand_restartGame is called after a game was loaded */
    u8 found;                  /* both icon files are on the card */
    u8 hasIcon, hasIconSys;
    s32 error; /* from the memory card library, or -4649 */
    SaveSlot slots[MC_SLOTS];

#ifdef __cplusplus
    void initialize() __asm__("McAccess_initialize");
    bool decodeData(int slot) __asm__("McAccess_decodeData");
#endif
} McAccess;

#endif
