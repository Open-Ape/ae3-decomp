#include "common.h"

typedef struct {
    u8 flag;
    u8 pad1[3];
    f32 f;
    u8 pad2[0x18];
    s128 v;
} Unk26A8AC;

void func_0026A8AC(Unk26A8AC **arg0, f32 fparg0, s128 arg1) {
    Unk26A8AC *temp_t6;

    temp_t6 = *arg0;
    temp_t6->v = arg1;
    temp_t6->f = fparg0;
    temp_t6->flag = 1;
}
