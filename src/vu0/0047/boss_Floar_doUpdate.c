#include "common.h"

/* matching device: enable the VU0 vector builtins with -mvu0-use-vf1-vf31. */
typedef float v4sf __attribute__((vector_size(16)));

/* The vector stores and the scaled difference suggest start and end positions. */
typedef struct {
    u8 pad[0x58];
    s32 state;
    u8 pad5C[4];
    s32 f60;
    u8 pad64[8];
    f32 f6C;
    u8 pad70[8];
    u8 f78;
    u8 pad79[0x77];
    s128 pos;
    u8 pad100[0x130];
    u8 f230[0x10];
    s128 start;
    f32 time;
    u8 pad254[12];
    s128 end;
    v4sf delta;
} boss_Floar;

extern u8 D_006310C4;
void func_00108148(void *);
void func_00104470(boss_Floar *, s32);
void func_0047E49C(boss_Floar *);
s128 func_0044BD3C(f32, f32, f32, f32);

void boss_Floar_doUpdate(boss_Floar *p)
{
    if (!D_006310C4) {
        func_00108148(p->f230);
        switch (p->state) {
        case 0:
        case 1:
            break;
        case 2:
            func_0047E49C(p);
            break;
        case 3: {
            s32 state = -1;
            if (!p->f78 && !(p->f6C > 0.0f))
                state = p->f60;
            if (state == 0) {
                s128 end = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
                v4sf delta = __builtin_mips5900_vsub(15, (v4sf)end, (v4sf)p->start, (v4sf)p->start);
                p->end = end;
                p->time = 0.04f;
                p->delta = __builtin_mips5900_vmulf(15, delta, 25.0f, delta);
                func_00104470(p, 1);
            }
            break;
        }
        }
        p->pos = p->start;
    }
}
