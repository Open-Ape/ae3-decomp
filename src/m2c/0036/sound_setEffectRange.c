#include "common.h"

extern f32 D_00697F20;

/* Sets how far sound effects are meant to be heard; scripts enlarge it. Nothing was found that reads the value. */
void sound_setEffectRange(f32 fparg0) {
    D_00697F20 = fparg0;
}
