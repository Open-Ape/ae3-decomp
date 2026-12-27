#include "game/entity/RangeCameraEntity.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

extern "C" {
extern const char D_0071AF08[];
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
void DbgDraw_construct(void *);
/* matching device: the definition takes integer vectors. The quadwords use the same registers. */
void DbgDraw_addLine(void *, s128, s128, s128, s128);
void EntityStateMachine_draw(void *);
/* matching device: the definition names the hidden result pointer as its first argument. */
Name EntityStateMachine_getStateName(void *);
void EntityTransform_drawLineTo(RangeCameraEntityTransform *, s128, s128);
void EntityTransform_drawBox(s128 *, s128, u8);
void EntityTransform_drawBlinkingBox(RangeCameraEntityTransform *, s128, f32);
/* matching device: the definition is variadic. The arguments use the same registers. */
void drawDebugTextAt(s128, const char *, void *, const Name &);
f32 Timer_get(f32 *);
s32 isDebugDisplayOn(void);
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

/* Draws the target, the line to it and the five shapes of each active part. */
extern "C" void RangeCameraEntity_draw(RangeCameraEntity *self)
{
    if (self->hasParts == 0)
        EntityStateMachine_draw(self->states);
    if (self->hasParts == 1)
        EntityStateMachine_draw(self->partStates);
    if (isDebugDisplayOn()) {
        EntityTransform_drawBox((s128 *)&self->cameraTransform.position, MakeVec4(1.0f, 1.0f, 1.0f, 1.0f), 0);
        if (!D_0072C6C8) {
            DbgDraw_construct(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        DbgDraw_addLine(D_0072C6E0, self->rangePosition, MakeVec4(1.0f, 0.0f, 0.0f, 1.0f), self->cameraTransform.position,
            MakeVec4(1.0f, 1.0f, 0.0f, 1.0f));
/* matching device: the definition is variadic. The arguments use the same registers. */
        drawDebugTextAt(self->rangePosition, D_0071AF08, &self->name, EntityStateMachine_getStateName(self->states));
        for (s32 i = 0; i < 4; i++) {
            /* matching device: the places are read relative to the object. */
            RangeCameraEntity *at = (RangeCameraEntity *)((u8 *)self + i * sizeof(RangeCameraEntityPart));
            if (at->settings.parts[0].active) {
                EntityTransform_drawBlinkingBox(&at->settings.parts[0].places[0], MakeVec4(0.0f, 0.0f, 1.0f, 1.0f), Timer_get(&self->time));
                EntityTransform_drawBlinkingBox(&at->settings.parts[0].places[1], MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), Timer_get(&self->time));
                EntityTransform_drawBlinkingBox(&at->settings.parts[0].places[2], MakeVec4(0.0f, 1.0f, 0.0f, 1.0f), Timer_get(&self->time));
                EntityTransform_drawBlinkingBox(&at->settings.parts[0].places[3], MakeVec4(1.0f, 0.0f, 1.0f, 1.0f), Timer_get(&self->time));
                EntityTransform_drawBlinkingBox(&at->settings.parts[0].places[4], MakeVec4(1.0f, 0.0f, 1.0f, 1.0f), Timer_get(&self->time));
                EntityTransform_drawLineTo(&at->settings.parts[0].places[1], MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), at->settings.parts[0].places[2].position);
            }
        }
    }
}
