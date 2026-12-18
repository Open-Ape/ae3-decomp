#include "common.h"

typedef struct { f32 x, y, z, w; s32 data[22]; } Record;
typedef struct { Record record; u8 pad[0x100 - sizeof(Record)]; } Slot;
typedef struct { u8 pad[0x26C]; Record current; } Owner;
typedef struct Context Context;
struct Context { Owner *(**vt)(Context *); };

extern Record D_00697080;
extern f32 D_006970EC, D_006970E8;
extern s32 D_00697074;
extern Slot *D_00697060;
void **func_0032161C(void);

void func_00322320(void)
{
    Record *src = &D_00697080;
    src->w = D_006970EC;
    *(f32 *)src = D_006970E8;
    if (D_00697074 == 0) {
        Context *ctx = (Context *)func_0032161C();
        ctx->vt[0](ctx)->current = *src;
    } else if (D_00697074 > 0) {
        u32 i = D_00697074 - 1;
        /* matching device: add the byte offset after the table base. */
        *(Record *)((u32)D_00697060 + (i << 8)) = *src;
    }
}
