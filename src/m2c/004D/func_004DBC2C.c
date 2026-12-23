/* matching device: free a0 for the result and keep the byte in s0 across the calls. */
#include "common.h"

/* The first slot after the destructor pair returns a record with a byte at offset 4. */
typedef struct Vt { void *pad[2]; u8 *(*get)(void *, u128); } Vt;
typedef struct Obj { Vt *vt; } Obj;

extern u128 D_006DFED0;
Obj *entities_find_0020B150(void *);
s32 isPlayer(s32);

s32 func_004DBC2C(u8 *in) {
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
            Obj *o = entities_find_0020B150(p + 0xE0);
            s ^= o->vt->get(o, D_006DFED0)[4];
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
