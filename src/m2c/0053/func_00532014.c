#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack two float lanes for interleaving */
static inline v4si Pair(f32 x, f32 y)
{
    v4si xy;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return xy;
}

typedef struct { u8 pad[0x58]; u64 flags; } Group;
typedef struct {
    u8 active;
    void *motion;
    s32 index;
    Group *labels;
    s32 a, b;
    v4si pos, scale;
    u8 pad40[0x20];
    s32 handle;
    u8 pad64[12];
    s32 selection, frame;
} Menu;

extern char D_006F2258[], D_006F1DB8[], D_006F21A0[], D_006F1DB0[], D_006F21B0[], D_006F21B8[], D_006F21C0[];
void func_002B574C(v4si *, const char *);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, v4si);
#else
void func_001E7614(s32, v4si, u8);
#endif
void func_001E7708(s32, v4si);
void func_002B4778(Group *, const char *);
void func_002B46E4(Group *, const char *);

void func_00532014(Menu *m, void *motion, s32 i, Group *labels, s32 a, s32 b)
{
    if (!m->active) {
        m->motion = motion;
        m->index = i;
        m->labels = labels;
        m->a = a;
        m->b = b;
        m->selection = -1;
        func_002B574C(&m->pos, D_006F2258);
        /* matching device: keep the shared pair in a separate register */
        v4si high;
        __asm__("por %0,$0,%1" : "=r"(high) : "r"(Pair(1.0f, 1.0f)));
        v4si pos = __builtin_mips5900_ppacw(high, Pair(88.0f, 128.0f));
        m->pos = pos;
        if (func_0037052C(m->handle) & 255)
#ifdef VERSION_SCPS_15096
            func_001E7614(func_003704E8(m->handle), pos);
#else
            func_001E7614(func_003704E8(m->handle), pos, 0);
#endif
        v4si scale = __builtin_mips5900_ppacw(high, Pair(0.6f, 0.6f));
        m->scale = scale;
        if (func_0037052C(m->handle) & 255)
            func_001E7708(func_003704E8(m->handle), scale);
        m->labels->flags |= 12;
        func_002B4778(m->labels, D_006F1DB8);
        func_002B4778(m->labels, D_006F21A0);
        func_002B46E4(m->labels, D_006F1DB0);
        func_002B46E4(m->labels, D_006F21B0);
        func_002B46E4(m->labels, D_006F21B8);
        func_002B46E4(m->labels, D_006F21C0);
        m->frame = 0;
        m->active = 1;
    }
}
