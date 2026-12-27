/* Drops all settings tables: at the end of the program. */
#include "exdb_registry.h"

typedef struct { void *table; } Functor;

extern u8 ExdbTableDestroyer_vtable[];
s32 ExdbTableDestroyer_construct(void *);
s32 ExdbTableDestroyer_destruct(void *);
s32 NameMap_forEachWithDestroyer(void *map, void *functor); /* calls the functor for each entry */
s32 NameMap_clear(void *map);                /* removes all entries */

void configPool_unloadAllTables(void)
{
    Functor destroy;
    ExdbTables *tables = exdbTables();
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
}
