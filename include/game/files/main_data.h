#ifndef GAME_FILES_MAIN_DATA_H
#define GAME_FILES_MAIN_DATA_H

#include "game/types.h"
#include "game/files/file_read.h"

/*
 * Which files are in memory while the game runs. Models, textures and motions lie in archives (".pck"). It is not enough to
 * read such a file: its contents are found by name only after they were entered into the tables of textures, models and so on
 * (Package_addResources). The objects here do both, for a whole directory at a time:
 *
 *   staticFiles          "/static": loaded when the game starts, stays until it ends (or starts again in another language)
 *   stageFiles           the directory of the present stage or menu, for example "/stage/onsen_b" or "/minigame/mgs/title"
 *   playerDataBuffer     the player without a costume
 *   costumeDataBuffer    the costume that is put on
 *   rcCarDataBuffer      the RC car
 *
 * The last three have memory of a fixed size, which is taken once when the game starts. So a costume can be changed in the
 * middle of a stage without asking the heap for memory. Nothing checks whether the files fit.
 */

#ifdef __cplusplus

/* A directory whose files are loaded, and whose archives are entered, as long as the object exists. The class name is not in
 * the executable. */
class PackDirectory {
public:
    char path[64];                          /* 0x00: nothing checks that the path fits */

    PackDirectory(const char *path);        /* waits until everything is there */
    ~PackDirectory();
};

/* What a StaticDataBuffer is doing. */
enum StaticDataState {
    STATIC_DATA_EMPTY = 0,
    STATIC_DATA_QUEUED = 1,                 /* the reader was asked for the files */
    STATIC_DATA_LOADED = 2,                 /* the files are in the buffer, but nobody finds their contents */
    STATIC_DATA_ENTERED = 3                 /* the archives are entered: ready to use */
};

struct StaticDataBufferImpl {
    s32 state;                              /* 0x00: a StaticDataState */
    u8 *memory;                             /* 0x04 */
    FileReadBufferAllocator allocator;      /* 0x08: puts the files into the memory */
    const char *parent;                     /* 0x20: the directory that contains all directories for this buffer */
    simd::Octaword name;                    /* 0x30: of the directory in the buffer */
    char path[64];                          /* 0x50: parent/name; cut off if it is longer */
    const char *effectGroup;                /* 0x90: "costume_nrm" or "costume"; 0 if there are no effects */

    StaticDataBufferImpl(const char *tag, int size, const char *parent, const char *effectGroup);
    ~StaticDataBufferImpl();
    void enterArchives();
    void removeArchives();
    void freeFiles();
    void request(const simd::Octaword &name, u8 later);
    bool holds(const simd::Octaword &name) const;
};

/* sizeof is 0xA0. */

/* Memory of a fixed size for the files of one directory at a time. */
class StaticDataBuffer {
public:
    StaticDataBufferImpl *impl;

    /* tag: the name of the memory in the heap, for messages. */
    StaticDataBuffer(const char *tag, int size, const char *parent, const char *effectGroup);
    ~StaticDataBuffer();
};

extern "C" {

extern PackDirectory *staticFiles;
extern PackDirectory *stageFiles;
extern StaticDataBuffer *playerDataBuffer;      /* 0x280000 bytes, directories below "/player" */
extern StaticDataBuffer *costumeDataBuffer;     /* 0x140000 bytes, directories below "/player" */
extern StaticDataBuffer *rcCarDataBuffer;       /* 0x19000 bytes, directories below "/player" */

/* Puts the directory with this name into the buffer; what was in it before is given up. Nothing is read if it is there
 * already. later = 0: waits, then everything is ready to use. Otherwise the files are only queued: call finishLoad until it
 * returns 1. Do not call it while the buffer is still loading. */
void StaticDataBuffer_load(StaticDataBuffer *self, const simd::Octaword &name, u8 later);
/* The second half of a load with later = 1. Returns 0 as long as the reader is busy, then enters the archives and returns 1. */
s32 StaticDataBuffer_finishLoad(StaticDataBuffer *self);
/* The contents are no longer found by name. The files stay in the buffer, so that loading the same name again
 * reads nothing from the disc. */
void StaticDataBuffer_removeArchives(StaticDataBuffer *self);
/* Name and path of the directory in the buffer. Nothing in the game calls these two. */
simd::Octaword *StaticDataBuffer_getName(StaticDataBuffer *self);
char *StaticDataBuffer_getPath(StaticDataBuffer *self);

/* Start and end of the game. */
void staticDataBuffers_create();
void staticDataBuffers_destroy();
void staticFiles_load();
void staticFiles_free();

/* Loads the directory of a stage, a menu or a small game, with its effects, and waits for it. */
void stageFiles_loadDirectory(const char *path);
/* The same for "/stage/" and the name of a stage. The file area.eff is freed at once, its effects are entered by then. */
void stageFiles_load(const char *stage);
void stageFiles_free();
/* Frees the files that are needed only while a stage is set up: placeholders, monkeys, tables, script, action sequences. */
void stageFiles_freeSetupFiles();
/* Reads these files again, for a new start of the same stage. */
void stageFiles_reload();
/* The path of the directory that is loaded. */
const char *stageFiles_getDirectory();

/* Read the files of the next stage or menu into free memory while the present one still runs; the FileReader copies them from
 * there when they are loaded. The first takes a path, the second the name of a stage. The setting "my:disable_preload" switches
 * this off. Asking for the same one again does nothing. */
void stageFiles_preloadDirectory(const char *path);
void stageFiles_preload(const simd::Octaword *stage);
/* Gives up what was preloaded and its memory. */
void stageFiles_endPreload();

}

#endif

#endif
