#include "common.h"
typedef struct { u128 a,b; } Name;
typedef struct { Name name; int id; } Item;
extern s8 D_0072D4C8;
// The linked address of D_00772780 is the active item at D_00772770 + 0x10.
extern Item D_00772780;
extern struct { u128 header; Item active; } D_00772770;
s32 func_0035E638(u32,s32);
s32 func_0035E474(u32);
static inline void stop(void)
{
    if (!D_0072D4C8) {
        Name blank;
        blank.a = 0;
        blank.b = 0;
        D_00772780.name.a = blank.a;
        D_00772780.name.b = blank.b;
        D_00772780.id = -1;
        D_0072D4C8 = 1;
    }
    if (D_00772770.active.id != -1) {
        func_0035E638(D_00772770.active.id,1);
        func_0035E474(D_00772770.active.id);
        D_00772770.active.id = -1;
    }
}

void func_002EB054(void) { stop(); }

void func_002EB250(void) { stop(); }
