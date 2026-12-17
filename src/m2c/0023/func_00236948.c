#include "common.h"

typedef struct { s128 a, b; } Key;
extern s32 D_00649910;
extern Key D_006E8D50;
extern s32 *func_00271710(void);
extern s32 func_003713F8(void *, const Key *);
extern s32 func_00236928(void);

s32 func_00236948(void)
{
    if (D_00649910 == 1) {
        void *table = func_00271710();
        Key key = D_006E8D50;
        if (!func_003713F8(table, &key))
            return (func_00236928() ^ 1) & 0xFF;
    }
    return 0;
}
