#include "game/entity/RangeCameraEntity.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

extern "C" {
extern const char D_0071AF08[];
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
void func_002478EC(void *);
/* matching device: the definition takes integer vectors. The quadwords use the same registers. */
void func_00247A9C(void *, s128, s128, s128, s128);
void EntityStateMachine_draw(void *);
/* matching device: the definition names the hidden result pointer as its first argument. */
Name func_00378974(void *);
void func_00379E7C(RangeCameraEntityTransform *, s128, s128);
void func_00379EF8(s128 *, s128, u8);
void func_00379FD0(RangeCameraEntityTransform *, s128, f32);
/* matching device: the definition is variadic. The arguments use the same registers. */
void func_0037A598(s128, const char *, void *, const Name &);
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
        func_00379EF8((s128 *)&self->cameraTransform.position, MakeVec4(1.0f, 1.0f, 1.0f, 1.0f), 0);
        if (!D_0072C6C8) {
            func_002478EC(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        func_00247A9C(D_0072C6E0, (s128)self->rangePosition, MakeVec4(1.0f, 0.0f, 0.0f, 1.0f), (s128)self->cameraTransform.position,
            MakeVec4(1.0f, 1.0f, 0.0f, 1.0f));
/* matching device: the definition is variadic. The arguments use the same registers. */
        func_0037A598((s128)self->rangePosition, D_0071AF08, &self->name, func_00378974(self->states));
        for (s32 i = 0; i < 4; i++) {
            /* matching device: the places are read relative to the object. */
            RangeCameraEntity *at = (RangeCameraEntity *)((u8 *)self + i * sizeof(RangeCameraEntityPart));
            if (at->settings.parts[0].active) {
                func_00379FD0(&at->settings.parts[0].places[0], MakeVec4(0.0f, 0.0f, 1.0f, 1.0f), Timer_get(&self->time));
                func_00379FD0(&at->settings.parts[0].places[1], MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), Timer_get(&self->time));
                func_00379FD0(&at->settings.parts[0].places[2], MakeVec4(0.0f, 1.0f, 0.0f, 1.0f), Timer_get(&self->time));
                func_00379FD0(&at->settings.parts[0].places[3], MakeVec4(1.0f, 0.0f, 1.0f, 1.0f), Timer_get(&self->time));
                func_00379FD0(&at->settings.parts[0].places[4], MakeVec4(1.0f, 0.0f, 1.0f, 1.0f), Timer_get(&self->time));
                func_00379E7C(&at->settings.parts[0].places[1], MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), (s128)at->settings.parts[0].places[2].position);
            }
        }
    }
}
