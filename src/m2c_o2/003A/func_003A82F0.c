#include "common.h"

typedef struct { u8 pad[6]; u16 value; u8 gap[4]; } Slot;
typedef struct { u8 pad[0x14]; u16 count; Slot *slots; } State;

int func_003A82F0(State *self, u16 index, u16 value)
{
    int result = 0xFFFF;
    if (index < self->count) {
        /* matching device: preserve the old halfword until after the replacement store */
        Slot *s = (Slot *)(index * 12 + (u32)self->slots);
        u16 old = *(volatile u16 *)&s->value;
        s->value = value;
        result = (u16)old;
    }
    return result;
}
