/* matching device: -fno-gcse preserves the cursor and list registers. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { void **first, **end, **limit; } List;
extern void *_Znwj(u32);
extern void func_0026BE00(void *, const u8 *);
extern void func_00515D40(List *, void **, void **);

void func_0026C3C4(List *list, const u8 *data)
{
    const u8 *p = data + 0x10;
    s32 i;
    for (i = 0; i < M2C_FIELD(data, s32 *, 0xC); i++) {
        void *item = _Znwj(0x70);
        func_0026BE00(item, p);
        void *value = item;
        void **pos = list->end;
        if (pos != list->limit) {
            if (pos)
                *pos = value;
            ++list->end;
        } else {
            func_00515D40(list, pos, &value);
        }
        s32 paddedBytes = ((M2C_FIELD(p, s32 *, 0x24) + 1) & ~1) * 8;
        s32 blockBytes = M2C_FIELD(p, s32 *, 0x20) * 16;

        const u8 *next = p + paddedBytes;
        next += blockBytes;
        p = next + 0x50;
    }
}
