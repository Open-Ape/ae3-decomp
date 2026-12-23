#include "common.h"

/* The two tables supply the thresholds and the weights for the three slots. */
struct Row { u8 gap[0x20]; s32 data[4]; };
struct Table;
struct Object {
    u8 gap[0x2390];
    f32 current;
    u8 pad[4];
    f32 maximum;
    u8 gap239C[0x74];
    Table *choices, *levels;
};
struct Weights { s32 *start, *end, *limit; };

extern "C" {
extern u8 D_00698E48[];
s32 func_001C5CFC(Table *);
Row *func_001C5D14(Table *, s32);
s32 func_00105BD4(s32, s32 *, s32);
void func_00105AC4(s32 *, void *, s32);
s32 func_00105B30(s32 *, s32);
void func_0048C0C0(Weights *, const s32 &);
s32 func_0036F508(void *, s32, s32);
s32 func_00105A28(void *, s32);
void boss_Rock_construct(void *, s32, s32);
void func_0048C270(s32 *, s32);

/* matching device: -mno-check-zero-division omits the redundant check on the constant divisor. */
void func_0048BD84(Object *p)
{
    s32 levels[16], distribution[3];
    s32 n = func_001C5CFC(p->levels);
    s32 percent = (s32)(p->current / p->maximum * 100.0f);
    for (s32 i = 0; i < n; ++i)
        levels[i] = func_001C5D14(p->levels, i)->data[0];
    s32 k = func_00105BD4(percent, levels, n);
    func_00105AC4(distribution, func_001C5D14(p->levels, k)->data + 1, 3);
    s32 count = 3 - func_00105B30(distribution, 3);
    n = func_001C5CFC(p->choices);
    Weights weights;
    /* matching device: keep the aligned allocator slot after the three vector pointers. */
    u8 allocator[16] __attribute__((aligned(16)));
    weights.limit = weights.end = weights.start = 0;
    for (s32 i = 0; i < n; ++i)
        func_0048C0C0(&weights, func_001C5D14(p->choices, i)->data[3]);
    s32 index = func_00105B30(weights.start, weights.end - weights.start);
    Row *row = func_001C5D14(p->choices, index);
    s32 offset = func_0036F508(D_00698E48, 0, 3);
    for (s32 i = 0; i < count; ++i) {
        s32 slot = (i + offset) % 3;
        s32 item = func_00105A28(row->data, slot) - 1;
        if ((slot ^ 1) | item)
            boss_Rock_construct(operator new(0x340), slot, item);
    }
    func_0048C270(weights.start, weights.limit - weights.start);
}
}
