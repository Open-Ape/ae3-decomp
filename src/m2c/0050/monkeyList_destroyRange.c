#include "common.h"

s32 *monkeyListIterator_increment(s32 *arg0);

void monkeyList_destroyRange(s32 *arg0, s32 *arg1) {
    if (*arg0 != *arg1) {
        do {
            monkeyListIterator_increment(arg0);
        } while (*arg0 != *arg1);
    }
}
