#include "quadword_pair.h"

/* Partial layouts used by the selection update routines. */
typedef struct {
    u8 pad00[0x24];
    s32 value;
    u8 pad28[4];
    s8 increasing;
} Entry;

typedef struct {
    u8 pad00[0x174];
    s32 state;
} Controller;

s32 *func_001524C0(s32, void *);
s32 func_0012FF24(s32, s32);
s32 func_00152250(Controller *, s32);
s32 func_00362178(const QuadwordPair *);
void *func_0038AA78(s32 *, s32);
extern QuadwordPair D_006CC5B0;
extern QuadwordPair D_006CC5D0;
extern QuadwordPair D_006CC5F0;
extern QuadwordPair D_006CC610;
extern s32 D_00699D38;
extern s32 D_006A5AAC;

void func_001578E0(Controller *controller)
{
    QuadwordPair key;
    Entry *entry;

    entry = (Entry *)func_001524C0((s32)controller, (void *)6);
    if ((s32)func_0038AA78(&D_00699D38, 0) == 5) {
        if (entry->value == 0x14) {
            key = D_006CC5B0;
            func_00362178(&key);
            controller->state = 0xE;
        } else if (func_0012FF24(D_006A5AAC, entry->value) != 0) {
            key = D_006CC5D0;
            func_00362178(&key);
            controller->state = 0xE;
        }
    } else if (func_00152250(controller, 1) != 0) {
        if (entry->value != 0x14) {
            key = D_006CC5F0;
            func_00362178(&key);
            entry->increasing = 1;
            entry->value++;
        }
    } else if ((func_00152250(controller, 0) != 0) && (entry->value != 0)) {
        key = D_006CC610;
        func_00362178(&key);
        entry->increasing = 0;
        entry->value--;
    }
}
