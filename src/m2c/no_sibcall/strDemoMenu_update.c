#include "common.h"
#include "game/entity/parts.h"

typedef struct {
    u8 pad[0x20];
    Entity *obj;
    u8 pad24[0xC];
} Entry;

typedef struct {
    u8 pad[4];
    Entry *entries;
} Table;

extern s32 D_006496FC;
extern Table *D_00647C94;
extern u128 D_006E6DC0; /* "Trigger" */
extern void *debugMenu_get(void);
extern s32 DebugMenu_getSelected(void *);
extern void DebugMenu_closeWindow(void *);

/* Starts the real-time demo that is selected in the debug menu and closes the window; nothing calls it in the finished
 * game. */
void strDemoMenu_update(void)
{
    if (D_006496FC & 0x200) {
        void *h = debugMenu_get();
        s32 n = DebugMenu_getSelected(h);
        s32 last = n - 1;
        if (n > 0) {
            u8 *e = (u8 *)D_00647C94->entries + last * sizeof(Entry);
            Entity *o = ((Entry *)e)->obj;
            TriggerPart *it = o->vtable->query(o, D_006E6DC0);
            if (it != 0) {
                it->vtable->set(it, 1);
                DebugMenu_closeWindow(h);
            }
        }
    }
}
