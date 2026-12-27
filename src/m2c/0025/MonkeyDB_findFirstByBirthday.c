#include "common.h"

void *MonkeyDB_findByBirthday();

void * MonkeyDB_findFirstByBirthday(s32 a0, s32 a1, s32 a2) {
    s32 sp0 = 0;
    return MonkeyDB_findByBirthday(a0, a1, a2, &sp0);
}
