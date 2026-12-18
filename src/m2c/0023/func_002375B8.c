#include "common.h"
typedef struct { s128 lo, hi; } Name;

s32 *func_002716BC(void);
s32 func_003713F8(void *, const Name *);
extern Name D_006E9370;
extern Name D_006E9390;
extern Name D_006E93B0;
extern Name D_006E93D0;

s32 func_002375B8(void)
{
    Name key;
    s32 *table = func_002716BC();
    s32 result;
    key = D_006E9370;
    if (((func_003713F8(table, &key) & 0xFF) ^ 1) == 0) {
        key = D_006E9390;
        if (((func_003713F8(table, &key) & 0xFF) ^ 1) == 0) {
            key = D_006E93B0;
            if (((func_003713F8(table, &key) & 0xFF) ^ 1) == 0) {
                key = D_006E93D0;
                result = ((func_003713F8(table, &key) & 0xFF) ^ 1) == 0;
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
