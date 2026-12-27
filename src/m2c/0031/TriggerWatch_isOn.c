#include "common.h"

u8 TriggerReference_isOn(s32 arg0);

s32 TriggerWatch_isOn(s32 *arg0) {
    return TriggerReference_isOn(arg0[0]);
}
