#include "common.h"

typedef struct {
    u8 pad[0x10];
    f32 def;
    f32 *ptr;
} Param;

extern Param D_00697658[];
void func_0034A9CC(f32 *o);

void func_0034A95C(f32 *o) {
    u32 i;
    f32 *p;

    ((s32 *)o)[0x3C] = 0;
    p = o;
    for (i = 0; i < 60; i++) {
        D_00697658[i].ptr = p;
        p++;
        *D_00697658[i].ptr = D_00697658[i].def;
    }
    func_0034A9CC(o);
}
