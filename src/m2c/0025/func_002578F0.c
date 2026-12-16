#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 width, height;
    u8 pad1C[0x14];
    void *motion;
    u8 pad34[0x7C];
    s32 *ids;
    u128 *positions;
} Grid;

static inline s32 *Item(s32 *ids, s32 i)
{
    /* matching device: preserve the operand order of the indexed address. */
    s32 *slot;
    __asm__("addu %0,%1,%2" : "=r"(slot) : "r"(ids), "r"(i * 4));
    return slot;
}

s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
void func_0038C3E8(void **);
void _ZdaPv(void *);

void func_002578F0(Grid *g)
{
    if (g->ids) {
        s32 y;
        for (y = 0; y < g->height; y++) {
            s32 x;
            for (x = 0; x < g->width; x++) {
                s32 i = x + y * g->width;
                if ((u8)func_0037052C(*Item(g->ids, i)))
                    func_001F0268((void *)func_003704E8(*Item(g->ids, i)));
            }
        }
        if (g->ids)
            _ZdaPv(g->ids);
        g->ids = 0;
    }
    if (g->positions) {
        _ZdaPv(g->positions);
        g->positions = 0;
    }
    func_0038C3E8(&g->motion);
}
