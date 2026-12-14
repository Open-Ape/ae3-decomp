#include "common.h"
#include "m2c_macros.h"

typedef struct { u8 bytes[16]; } Element;
typedef struct { Element *first, *last, *limit; } Buffer;

extern s32 func_00516178(s32, s32, s32, s32);
extern void func_00516044(u8 *, u8 *, s32);
extern void func_00516010(s32, s32);

void func_005160C4(Buffer *buf, u32 count)
{
    Element *first = buf->first;
    if ((u32)(buf->limit - first) < count) {
        Element *last = buf->last;
        s32 used = last - first;
        Element *data = (Element *)func_00516178((s32)buf, count, (s32)first, (s32)last);
        func_00516044((u8 *)buf->first, (u8 *)buf->last, 0);
        func_00516010((s32)buf->first, buf->limit - buf->first);
        buf->last = data + used;
        buf->first = data;
        buf->limit = data + count;
    }
}
