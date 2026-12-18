/* matching device: -O2 -G0 -fno-schedule-insns keeps the flag reset between the saves and loads. */
#include "common.h"

/* Types are inferred from the field offsets and the count check. */
typedef struct { u8 pad[8]; s32 value; } Entry;
typedef struct { u8 pad[0x38]; Entry *entry; s32 count; } List;
typedef struct { u8 pad[0x60]; f32 value; } Source;
typedef struct {
    u8 pad[0x14];
    void *h14;
    u8 pad18[0x48];
    List *list;
    u8 pad64[0x4A4];
    f32 f508;
    u8 pad50C[0x324];
    f32 f830, f834, f838, f83C;
    _Bool b840;
    u8 pad841[0x13];
    _Bool b854;
    u8 pad855[0xB];
    Source *source;
} State;

void func_00276DF4(void *, s32, s32, s32);

s32 func_00195728(State *p)
{
    s32 limit = 2;
    f32 zero = 0.0f;
    List *list;
    s32 value;

    p->b854 = 0;
    list = p->list;
    f32 x = p->source->value;
    p->f834 = zero;
    p->f83C = x;
    p->f838 = 40.0f;
    p->f830 = zero;
    p->b840 = 0;

    if (limit < list->count) {
        value = list->entry->value;
    } else {
        value = 0;
    }
    func_00276DF4(p->h14, value, 0, 0);
    p->f508 = 5.0f;
    return 0;
}
