#ifndef EXDB_REGISTRY_H
#define EXDB_REGISTRY_H

/* The game's settings that are read from data files ("exdb", tables of values), for C. Two archives hold them: one for
   the whole game, which is read at the start (func_00246738), and one for each stage (func_00246AD4). A table is read
   in three steps:

     exdbFiles()       where the data of each table lies in the archive, by the name of the table
     exdbAllocator()   the memory for the values. The name of its class is from the game's own debug text
                       "<unnamed>::LocalExdbAllocator::LocalExdbAllocator()" at 0x006EA750. That constructor has no copy
                       of its own in the game: it is built into every function that asks for the allocator.
     exdbTables()      the finished tables, by name

   The three objects are static variables of functions, which are set up on the first call. All other names are
   inferred. */

#include "common.h"

typedef struct {
    s128 lo, hi;
} ExdbName;

/* The data of one table in the archive. */
typedef struct {
    s32 data, size;
} ExdbFile;

/* Hands out one block of memory from its start to its end. The memory of a stage's tables begins behind that of the
   tables for the whole game and is used again for the next stage. */
typedef struct {
    void *table;
    void *memory;
    s32 used, stageStart;
} LocalExdbAllocator;

typedef struct {
    s32 game, stage; /* maps */
    u8 gameComplete; /* set when the tables for the whole game are read: the next ones belong to a stage */
} ExdbTables;

extern s8 D_0072D418[], D_0072D420, D_0072D428, D_0072D430;
extern LocalExdbAllocator D_007725D0;
extern ExdbTables D_007725E0;
extern u8 D_006AF000[];   /* the virtual table of LocalExdbAllocator */
extern char D_006EA750[]; /* "<unnamed>::LocalExdbAllocator::LocalExdbAllocator()" */
extern char D_006EA788[]; /* "configpool" */

s32 func_0036D498(void *map); /* sets up an empty map */
s32 func_00505B90(void *map); /* the same */
void func_00247364(void);     /* deletes exdbFiles() */
void func_00247384(void);     /* deletes exdbTables() */
s32 atexit(void (*)(void));
void *func_0036EDAC(s32 size, const char *name, const char *function);

enum { EXDB_MEMORY = 0x24000 };

static inline void *exdbFiles(void)
{
    if (D_0072D430 == 0) {
        func_0036D498(D_0072D418);
        /* matching device: keep the guard store before the remaining initialization, here and below. */
        *(volatile s8 *)&D_0072D430 = 1;
        atexit(func_00247364);
    }
    return D_0072D418;
}

static inline LocalExdbAllocator *exdbAllocator(void)
{
    if (D_0072D428 == 0) {
        D_007725D0.table = D_006AF000;
        D_007725D0.memory = func_0036EDAC(EXDB_MEMORY, D_006EA788, D_006EA750);
        *(volatile s8 *)&D_0072D428 = 1;
        D_007725D0.stageStart = 0;
        D_007725D0.used = 0;
    }
    return &D_007725D0;
}

static inline ExdbTables *exdbTables(void)
{
    if (D_0072D420 == 0) {
        func_00505B90(&D_007725E0.game);
        func_00505B90(&D_007725E0.stage);
        *(volatile s8 *)&D_0072D420 = 1;
        D_007725E0.gameComplete = 0;
        atexit(func_00247384);
    }
    return &D_007725E0;
}

/* A finished table in the registry. */
typedef struct {
    void *table;
    void *values;
    void *type;
    s32 content;
} ExdbEntry;

extern s32 D_006EADA8[];
s32 Octaword_fromText(ExdbName *, const char *);
ExdbFile *func_0036D6F4(void *map, const ExdbName *);
s32 func_0036D610(void *map, const ExdbName *, void *value);
void *_Znwj(u32);

/* Defines a function that reads one table and adds it to the registry. The game has one for each type of table; they
   came from a template. table_: the virtual table of the entry; read: makes the values from the data; type_: gives the
   description of the values. */
#define DEFINE_EXDB_READER(function, table_, read, type_) \
    extern s32 table_[]; \
    void read(void *content, s32 data, s32 size, void *allocator); \
    void *type_(void); \
    void function(const char *name) \
    { \
        ExdbName key; \
        Octaword_fromText((exdbFiles(), &key), name); \
        ExdbFile *file = func_0036D6F4(D_0072D418, &key); \
        ExdbEntry *entry = _Znwj(sizeof(ExdbEntry)); \
        LocalExdbAllocator *allocator = exdbAllocator(); \
        entry->values = 0; \
        entry->type = D_006EADA8; \
        entry->table = table_; \
        s32 size = file ? file->size : 0; \
        s32 data = file ? file->data : 0; \
        read(&entry->content, data, size, allocator); \
        void *type = type_(); \
        entry->values = &entry->content; \
        entry->type = type; \
        ExdbTables *tables = exdbTables(); \
        Octaword_fromText(&key, name); \
        if (tables->gameComplete) \
            func_0036D610(&tables->stage, &key, entry); \
        else \
            func_0036D610(&tables->game, &key, entry); \
    }

#endif
