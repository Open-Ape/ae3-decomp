#include "common.h"

s32 entity_existsAndIsPlayer(s32);

/* The answer is not used: the functions in this slot of the sibling tables, most of them empty, have no result. */
void RoundCameraEntity_onTouch(s32 arg0, s32 arg1) {
    entity_existsAndIsPlayer(arg1);
}
