#include "quadword_pair.h"

s32 ExdbMonkeyProfile_getTypeName(void);
s32 configPool_findTable(const void *, s32);
s32 ExdbMonkeyProfile_findRow(u8 **, QuadwordPair);
s32 ExdbMonkeyProfile_getRow(void **, s32);
extern const u8 D_00717740[];

/* Finds the settings of the named monkey, from which the order takes the number of the monkey when it is made. */
s32 OrderMonkeyCapWait_findProfile(void *self, const QuadwordPair *source) {
    s32 table = configPool_findTable(D_00717740, ExdbMonkeyProfile_getTypeName());
    s32 result = ExdbMonkeyProfile_findRow((u8 **)table, COPY_QUADWORD_PAIR(*source));
    if (result != 0) {
        return result;
    }
    return ExdbMonkeyProfile_getRow((void **)table, 0);
}
