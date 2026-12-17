#include "common.h"

typedef struct { s128 a, b; } Key;
extern Key D_0070DD50;
extern s32 *func_002716BC(void);
extern s32 func_003713F8(void *, const Key *);

s32 func_00330BD8(u8 **self)
{
    u8 *p = self[1];
    s16 found;
    if (!(*(s32 *)(p + 0x48C) & 0x800) && p[0x43C] && (*(s32 *)(p + 0x470) & 8)) {
        void *table = func_002716BC();
        Key key = D_0070DD50;
        found = !((func_003713F8(table, &key) & 0xFF) ^ 1);
        if (found)
            return 1;
    }
    return 0;
}
