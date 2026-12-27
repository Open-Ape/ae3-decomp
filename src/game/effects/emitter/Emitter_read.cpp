/* matching device: -fno-schedule-insns keeps the test of the first answer in front of the preparation of the second call. */
#include "game/effects/emitter.h"

/*
 * Called for each tag in <Element>, with the text in it: a setting of all elements or one of all emitters. EFFECT_FAILED if it is
 * neither. In files before version 1.04 the ends of three of the values were always meant as offsets to their starts.
 */
s32 Emitter::read(const simd::Octaword *setting, ParameterText *text)
{
    /* matching device: both answers go through the register t7. */
    register s32 failed asm("t7") = Element::read(setting, text) & EFFECT_FAILED;
    s32 result = 0;
    if (failed) {
        register s32 failure asm("t7") = ParameterSet_read(&emission, setting, text) ? 0 : EFFECT_FAILED;
        result = failure;
        if (failure)
            goto done;
        if (text->version < 104) {
            if (emission.birthRate.curve.function != (CurveFunction)EffectCurve_constant)
                emission.birthRate.curve.offset.on = true;
            if (emission.birthInterval.curve.function != (CurveFunction)EffectCurve_constant)
                emission.birthInterval.curve.offset.on = true;
            if (emission.angle.curve.function != (CurveFunction)EffectCurve_constant)
                emission.angle.curve.offset.on = true;
        }
    }
done:
    return result;
}
