#include "common.h"

struct Name;

s32 monkeyEvents_get(s32 *arg0, s32 arg1) {
    return *arg0 + (arg1 * 0x1C);
}
