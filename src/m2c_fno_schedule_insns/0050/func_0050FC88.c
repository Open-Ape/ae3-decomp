/* matching device: -Os -G0 -fno-schedule-insns preserves the retail instruction order. */
#include "common.h"

typedef struct {
    u128 a;
    u128 b;
    u128 e;
    f32 c;
    u8 d;
} Item;

Item *func_0050FC88(Item *start, Item *end, Item *out)
{
    while (start != end) {
        if (out) {
            u128 a = start->a;
            out->a = a;
            u128 b = start->b;
            f32 c = start->c;
            u128 e = start->e;
            u8 d = start->d;
            out->b = b;
            out->e = e;
            out->c = c;
            out->d = d;
        }
        ++start;
        ++out;
    }
    return out;
}
