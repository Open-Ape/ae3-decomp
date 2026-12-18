#include "common.h"

typedef struct { s32 id[4]; } Four;
typedef struct { s32 id[5]; } Five;
typedef struct { s32 id[6]; } Six;
typedef struct {
    u32 unused;
    u8 active;
    s32 id;
} Item;
typedef struct {
    u8 pad[0x6C];
    void *source;
    u8 gap[12];
    s32 type;
    Item *item;
    f32 amount;
} State;

extern Four D_007128E8;
extern Five D_007128F8;
extern Six D_00712910;
extern u8 D_00698E48[];
void func_00315BAC(Item *);
s32 func_00343800(void *);
f32 func_0036F4D4(void *);
s32 func_0036F508(void *, s32, s32);

void func_0034B84C(State *state)
{
    Four a;
    Five b;
    Six c;
    s32 *ids;
    s32 count;
    Item *item;
    f32 threshold;

    if (!state->item || !state->item->active)
        return;
    if (state->type == 3) {
        a = D_007128E8;
        ids = a.id;
        count = 4;
    } else if (!func_00343800(state->source)) {
        b = D_007128F8;
        ids = b.id;
        count = 5;
    } else {
        c = D_00712910;
        ids = c.id;
        count = 6;
    }
    threshold = (state->amount - 0.6f) * 0.83333325f;
    if (state->type != 3 && func_0036F4D4(D_00698E48) < threshold) {
        if (func_0036F4D4(D_00698E48) < 0.2f) {
            item = state->item;
            func_00315BAC(item);
            item->id = 9;
        } else {
            item = state->item;
            func_00315BAC(item);
            item->id = 8;
        }
    } else {
        s32 id = ids[func_0036F508(D_00698E48, 0, count)];
        Item *selected = state->item;
        func_00315BAC(selected);
        selected->id = id;
    }
    item = state->item;
    func_00315BAC(item);
    item->active = 0;
    state->item = 0;
}
