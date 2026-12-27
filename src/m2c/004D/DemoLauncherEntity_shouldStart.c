/* matching device: free a0 for the result and keep the byte in s0 across the calls. */
#include "common.h"
#include "game/entity/parts.h"

extern u128 D_006DFED0; /* "Trigger" */
Entity *entities_findByName(void *);
s32 isPlayer(s32);

/* Tells whether the demo starts now: the player touches the box, or without a box the watched trigger has the wanted
 * state. */
s32 DemoLauncherEntity_shouldStart(u8 *in) {
    u8 *p = in;
    asm("" : "+r"(p));
    asm("" : : "r"(p) : "a0");
    register s32 r asm("a0") = 1;
    if (p[0x3A1] == 0) {
        /* matching device: the extra case keeps the two boolean paths in release order. */
        switch (p[0x440] == 0) {
        case 0:
            r = 0;
            if (p[0x430] != 0) {
                r = *(s32 *)(p + 0x438);
                s32 ok = isPlayer(r);
                r = 1;
                if (!ok) r = 0;
            }
            break;
        case 1: {
            register s32 s asm("s0") = p[0x160];
            Entity *entity = entities_findByName(p + 0xE0);
            s ^= ((TriggerPart *)entity->vtable->query(entity, D_006DFED0))->on;
            /* matching device: keep the XOR in the saved byte register. */
            asm("" : "+r"(s));
            r = !s;
            break;
        }
        case 2:
        default:
            r = 0;
            break;
        }
    }

    return r;
}
