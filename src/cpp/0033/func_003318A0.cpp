#include "common.h"

extern "C" f32 func_003318A0(void *self, f32 elapsed)
{
    f32 *timer = static_cast<f32 *>(self);
    if (timer[1] != 0.f)
        return ((elapsed / timer[1]) >? 0.f) <? 1.f;
    return 1.f;
}
