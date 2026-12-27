#include "common.h"
#include "game/entity/parts.h"

typedef struct Key Key;
typedef struct SHandle SHandle;
void ScrollConsole_print(void *, const char *, ...);
SHandle *scrollConsoles_find(const char *);
Entity *entities_find(const Key *);
s32 SHandle_h2p(s32);
void SeEntityHolder_add(void *, void *);
extern s128 D_00717930; /* "SeEntHolder" */
extern const char D_00717940[], D_00717948[], D_007179B8[];

s32 OrderAddEntitySe_run(u8 *arg0)
{
    /* matching device: compute the second argument in a1 before branching on the virtual result. */
    register void *data asm("a1");
    const Key *key = (const Key *)(arg0 + 0x70);
    Entity *entry = entities_find(key);
    if (entry != 0) {
        SeEntityHolderPart *sounds = entry->vtable->query(entry, D_00717930);
        data = arg0 + 0x50;
        if (sounds != 0) {
            SeEntityHolder_add(sounds, data);
        } else {
            ScrollConsole_print((void *)SHandle_h2p((s32)scrollConsoles_find(D_00717940)), D_00717948, key);
        }
    } else {
        ScrollConsole_print((void *)SHandle_h2p((s32)scrollConsoles_find(D_00717940)), D_007179B8, key);
    }
    return 1;
}
