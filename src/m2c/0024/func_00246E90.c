/* Drops the settings tables of the stage. */
#include "exdb_registry.h"

typedef struct { void *table; } Functor;

extern u8 D_006AEFD0[];
s32 func_00505BD4(void *);
s32 func_0036D8C8(void *map, void *functor); /* calls the functor for each entry */
s32 func_0036D7FC(void *map);                /* removes all entries */

void func_00246E90(void)
{
    Functor destroy;
    ExdbTables *tables = exdbTables();
    destroy.table = D_006AEFD0;
    func_0036D8C8(&tables->stage, &destroy);
    func_00505BD4(&destroy);
    func_0036D7FC(&tables->stage);
    exdbAllocator();
    D_007725D0.used = D_007725D0.stageStart;
}
