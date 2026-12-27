/*
 * What all elements (parts) of an effect have in common: when they begin, how long they live and whether they are switched off.
 * The elements themselves are the emitters; they call these functions for their own part of the work.
 */
#include "game/effects/element.h"

extern "C" f32 effects_secondsPerField;     /* 1/60, or 1/50 on PAL */

Element::Element(const simd::Octaword &text, const char *ofClass) : name(text), className(ofClass), hidden(0)
{
}

Element::~Element()
{
}

/* Called for each tag inside <Element> with the text in it. */
s32 Element::read(const simd::Octaword *setting, ParameterText *text)
{
    return ParameterSet_read(&settings, setting, text) ? 0 : EFFECT_FAILED;
}

s32 Element::load()
{
    return 0;
}

void Element::releaseParameters()
{
    ParameterSet_clear(&settings);
}

/* Registers the three settings with their ranges and defaults. (One expression: see EfxDevInfo::EfxDevInfo.) */
ElementSettings::ElementSettings()
{
    f32 field = effects_secondsPerField;
    f32 standard;

    ParameterSet_add(this, new FloatParameter(EffectName("BirthTime"), &birthTime, 0.0f, field * 999.0f, field, 0.0f)),
    standard = field * 60.0f,
    ParameterSet_add(this, new FloatParameter(EffectName("Life"), &life, 0.0f, field * 999.0f, field, standard)),
    ParameterSet_add(this, new ByteParameter(EffectName("Mask"), &mask.on, 0, 1, 1, false));
}

/* Called in each field for all elements that are at work in an effect. The caller, RunningElementList_update, deletes the ended
 * ones. */
s32 RunningElement_update(RunningElement *self, f32 seconds)
{
    s32 state = self->step(seconds);
    if (state != ELEMENT_ENDED)
        self->time += seconds;
    return state;
}
