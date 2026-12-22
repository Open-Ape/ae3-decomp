#include "common.h"
#include "m2c_macros.h"

void **func_0041B800();                      /* extern */
M2C_UNK func_00627128();  /* extern */
extern M2C_UNK D_006CE1A0;

typedef struct { void *a; s32 b; s32 c; s32 d; s32 e; } S16EDC4;
void func_0016EDC4(S16EDC4 **arg0) {
    u8 sp[0x20];
    S16EDC4 *t = (S16EDC4 *)func_0041B800(0x14);
    func_00627128(t, &D_006CE1A0, sp);
    t->b = 0; t->c = 0; t->d = 0; t->e = 0;
    *arg0 = t;
}
