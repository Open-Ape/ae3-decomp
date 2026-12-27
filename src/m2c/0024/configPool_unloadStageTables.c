/* Drops the settings tables of the stage. */
#include "exdb_registry.h"

typedef struct { void *table; } Functor;

extern u8 ExdbTableDestroyer_vtable[];
s32 ExdbTableDestroyer_destruct(void *);
s32 NameMap_forEachWithDestroyer(void *map, void *functor); /* calls the functor for each entry */
s32 NameMap_clear(void *map);                /* removes all entries */

void configPool_unloadStageTables(void)
{
    Functor destroy;
    ExdbTables *tables = exdbTables();
    destroy.table = ExdbTableDestroyer_vtable;
    NameMap_forEachWithDestroyer(&tables->stage, &destroy);
    ExdbTableDestroyer_destruct(&destroy);
    NameMap_clear(&tables->stage);
    exdbAllocator();
    D_007725D0.used = D_007725D0.stageStart;
}
