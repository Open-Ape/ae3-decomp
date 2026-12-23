/* Reads the settings tables of a stage. They replace those of the stage before. */
#include "exdb_registry.h"

typedef struct {
    void *table;
    s32 pad[3];
} Functor;

/* The list of the tables in the archive. */
typedef struct { s32 w[4]; } Reader;
typedef struct { s32 a; s32 index; s32 pad[2]; } List;
typedef struct { const char *name; s32 pad; s32 data, size; } Item;

extern u8 D_006AEFD0[], D_006AEFE8[];
extern char D_006EA748[]; /* "exdb" */

s32 func_00505B68(void *);
s32 func_00505BD4(void *);
s32 func_0036D8C8(void *map, void *functor); /* calls the functor for each entry */
s32 func_0036D7FC(void *map);                /* removes all entries */
s32 func_00246664(const char *stage);        /* opens the archive of a stage */
s32 func_0024721C(void);                     /* reads the tables */
s32 func_0026DD4C(Reader *, s32);
s32 func_0026D030(List *);
s32 func_0026DF38(Reader *, void *, List *);
s32 func_0026D120(List *);
Item *func_0026D214(List *, s32);
s32 func_0026D0D0(List *);
s32 func_0026DDC8(Reader *);

static inline void openList(Reader *reader, char *name, List *list)
{
    func_0026D030(list);
    list->index = 0;
    func_0026DF38(reader, name, list);
}

static inline s32 done(const List *list, s32 count) { return list->index >= count; }

void func_00246AD4(const char *stage)
{
    Functor destroy;
    Reader reader;
    List list;
    ExdbName key;
    Functor destroyFile;
    s32 archive;
    ExdbTables *tables = exdbTables();
    destroy.table = D_006AEFD0;
    func_0036D8C8(&tables->stage, &destroy);
    func_00505BD4(&destroy);
    func_0036D7FC(&tables->stage);
    exdbAllocator();
    D_007725D0.used = D_007725D0.stageStart;
    archive = func_00246664(stage);
    if (archive) {
        func_0026DD4C(&reader, archive);
        openList(&reader, D_006EA748, &list);
        for (; !done(&list, func_0026D120(&list)); list.index++) {
            const char *name;
            s32 data, size;
            ExdbFile *file;
            exdbFiles();
            name = func_0026D214(&list, list.index)->name;
            data = func_0026D214(&list, list.index)->data;
            size = func_0026D214(&list, list.index)->size;
            Octaword_fromText(&key, name);
            file = _Znwj(sizeof(ExdbFile));
            file->data = data;
            file->size = size;
            func_0036D610(D_0072D418, &key, file);
        }
        func_0026D0D0(&list);
        func_0026DDC8(&reader);
    }
    func_0024721C();
    exdbFiles();
    destroyFile.table = D_006AEFE8;
    func_0036D8C8(D_0072D418, &destroyFile);
    func_00505B68(&destroyFile);
    func_0036D7FC(D_0072D418);
}
