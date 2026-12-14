#include "common.h"
#include "m2c_macros.h"

typedef struct { u8 bytes[16]; } Element;
typedef struct { Element *first, *last, *limit; } Buffer;

extern M2C_UNK *func_004FEB2C(s32, s32, s32, s32);
extern void func_0046327C(u8 *, u8 *, s32);
extern void func_004632AC(s32, s32);

void func_004FEA78(Buffer *buf, u32 count)
{
    Element *first = buf->first;
    if ((u32)(buf->limit - first) < count) {
        Element *last = buf->last;
        s32 used = last - first;
        Element *data = (Element *)func_004FEB2C((s32)buf, count, (s32)first, (s32)last);
        func_0046327C((u8 *)buf->first, (u8 *)buf->last, 0);
        func_004632AC((s32)buf->first, buf->limit - buf->first);
        buf->last = data + used;
        buf->first = data;
        buf->limit = data + count;
    }
}
