#include "common.h"

/* The two words at 8 are copied together from the default state. */
typedef struct { s32 a, b; } Pair;
typedef struct {
    void *table;
    s32 owner;
    Pair state;
    s32 value10, value14, value18, value1C;
    u8 flag;
    u8 pad21[0xF];
    s128 first, second;
    s32 value50;
    u8 pad54[0xC];
    s128 third;
    s64 serial;
    u8 pad78[8];
    s32 value80;
} Object;

extern s64 D_006A2F28;
extern u8 D_006B12C0[];
extern const Pair D_00707350;

void func_0056C16C(Object *self, s32 owner, s32 a, s32 b)
{
    /* matching device: retain the 16-byte stack frame. */
    u128 slot[1];
    s64 serial;

    self->owner = owner;
    serial = D_006A2F28++;
    self->value18 = a;
    /* matching device: separate the pair copy from the argument stores. */
    __asm__("" : "+r"(self));
    self->state = D_00707350;
    /* matching device: load 10 between the pair stores. */
    __asm__("" : "+r"(self));
    self->value80 = 10;
    self->value1C = b;
    self->table = D_006B12C0;
    self->serial = serial;
    self->first = 0;
    self->value10 = 0;
    self->second = 0;
    self->value14 = 0;
    self->flag = 0;
    self->value50 = 0;
    /* matching device: materialize the last quadword separately. */
    __asm__("" : "+r"(self));
    self->third = 0;
}
