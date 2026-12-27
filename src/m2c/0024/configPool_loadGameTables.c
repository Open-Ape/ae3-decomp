/* Reads the settings tables for the whole game from the archive /startup/exdb_common.pck. */
#include "exdb_registry.h"

typedef struct {
    void *table;
    s32 pad[3];
} Functor;

/* The list of the tables in the archive. */
typedef struct { s32 w[4]; } Reader;
typedef struct { s32 a; s32 index; s32 pad[2]; } List;
typedef struct { const char *name; s32 pad; s32 data, size; } Item;

extern u8 ExdbTableDestroyer_vtable[], ExdbFileDestroyer_vtable[];
extern char D_006EA748[]; /* "exdb" */
extern char D_006EA798[]; /* "/startup/exdb_common.pck.sz" */
extern char D_006EA7B8[]; /* "/startup/exdb_common.pck" */

s32 ExdbFileDestroyer_destruct(void *);
s32 ExdbTableDestroyer_construct(void *);
s32 ExdbTableDestroyer_destruct(void *);
s32 NameMap_forEachWithDestroyer(void *map, void *functor); /* calls the functor for each entry */
s32 NameMap_clear(void *map);                /* removes all entries */
s32 configPool_readGameTables(void);                     /* reads the tables */
s32 fileReader(void);
s32 FileReader_getDefaultAllocator(s32);
s32 FileReader_load(s32, void *, s32, s32);
s32 FileReader_free(s32, void *);
s32 PackageReader_construct(Reader *, s32);
s32 PackageSection_construct(List *);
s32 PackageReader_getSection(Reader *, void *, List *);
s32 PackageSection_getCount(List *);
Item *PackageSection_getEntry(List *, s32);
s32 PackageSection_destruct(List *);
s32 PackageReader_destruct(Reader *);

static inline void openList(Reader *reader, char *name, List *list)
{
    PackageSection_construct(list);
    list->index = 0;
    PackageReader_getSection(reader, name, list);
}

static inline s32 done(const List *list, s32 count) { return list->index >= count; }

void configPool_loadGameTables(void)
{
    Functor destroy;
    Reader reader;
    List list;
    ExdbName key;
    Functor destroyFile;
    s32 archives;
    ExdbTables *tables;

    archives = fileReader();
    tables = exdbTables();
    destroy.table = ExdbTableDestroyer_vtable;
    NameMap_forEachWithDestroyer(&tables->game, &destroy);
    ExdbTableDestroyer_destruct(&destroy);
    NameMap_clear(&tables->game);
    ExdbTableDestroyer_construct(&destroy);
    NameMap_forEachWithDestroyer(&tables->stage, &destroy);
    ExdbTableDestroyer_destruct(&destroy);
    NameMap_clear(&tables->stage);
    tables->gameComplete = 0;
    exdbAllocator();
    D_007725D0.stageStart = 0;
    D_007725D0.used = 0;

    PackageReader_construct(&reader, FileReader_load(archives, D_006EA798, FileReader_getDefaultAllocator(archives), 0));
    openList(&reader, D_006EA748, &list);
    for (; !done(&list, PackageSection_getCount(&list)); list.index++) {
        const char *name;
        s32 data, size;
        ExdbFile *file;
        exdbFiles();
        name = PackageSection_getEntry(&list, list.index)->name;
        data = PackageSection_getEntry(&list, list.index)->data;
        size = PackageSection_getEntry(&list, list.index)->size;
        Octaword_fromText(&key, name);
        file = _Znwj(sizeof(ExdbFile));
        file->data = data;
        file->size = size;
        NameMap_add(D_0072D418, &key, file);
    }
    PackageSection_destruct(&list);
    FileReader_free(archives, D_006EA7B8);
    configPool_readGameTables();
    exdbFiles();
    destroyFile.table = ExdbFileDestroyer_vtable;
    NameMap_forEachWithDestroyer(D_0072D418, &destroyFile);
    ExdbFileDestroyer_destruct(&destroyFile);
    NameMap_clear(D_0072D418);
    exdbTables()->gameComplete = 1;
    exdbAllocator();
    D_007725D0.stageStart = D_007725D0.used;
    PackageReader_destruct(&reader);
}
