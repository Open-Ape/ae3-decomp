/* Replaces the stream buffer of D_00649728: releases the current ones (func_0026EFF4 / func_0026EEF4),
   creates a 0x18-byte buffer over arg with func_001DD930 and sets its read position, block count (size / 6)
   and last index (-1). */
#include "common.h"

typedef struct Buf {
    s32 data;
    u32 size;
    s32 pad8;
    s32 pos;
    u32 blocks;
    s32 last;
} Buf;

typedef struct Owner {
    u8 pad[0x38];
    void *other;
    Buf *buf;
} Owner;

extern Owner *D_00649728;
void func_0026EFF4(void);
void func_0026EEF4(void);
void *_Znwj(u32);
s32 func_001DD6B0(void);
void func_001DD930(Buf *, void *, s32, s32);

void func_0026EF44(void *arg)
{
    Owner *o;
    Buf *b;
    if (D_00649728->buf)
        func_0026EFF4();
    if (D_00649728->other)
        func_0026EEF4();
    o = D_00649728;
    b = _Znwj(0x18);
    func_001DD930(b, arg, func_001DD6B0(), 0);
    o->buf = b;
    b->pos = b->data;
    b->blocks = b->size / 6;
    b->last = -1;
}
