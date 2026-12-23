#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void *entities_find_0020B130(const void *);
extern M2C_UNK D_006A3788;
extern M2C_UNK D_006BA170;

void *func_0044F73C(void *source) {
    /* matching device: retain both 32-byte key copies for the lookup. */
    s128 a[2], b[2];
    void *key;
    s128 low;
    s128 high;
    void *result;

    result = _Znwj(0x40);

    M2C_FIELD(result, s32 *, 0x34) = 0;
    low = M2C_FIELD(source, s128 *, 0x10);
    high = M2C_FIELD(source, s128 *, 0x20);
    a[0] = low;
    a[1] = high;
    b[0] = low;
    b[1] = high;
    key = result + 0x10;
    M2C_FIELD(result, M2C_UNK **, 4) = &D_006BA170;
    M2C_FIELD(result, _Bool *, 0x30) = 1;
    M2C_FIELD(result, M2C_UNK **, 0) = &D_006A3788;
    M2C_FIELD(result, s128 *, 0x10) = low;
    M2C_FIELD(result, s128 *, 0x20) = b[1];
    if (entities_find_0020B130(key) != NULL) {
        M2C_FIELD(result, s32 *, 0x34) = (s32) M2C_FIELD(entities_find_0020B130(key), s32 *, 0x58);
    }
    return result;
}
