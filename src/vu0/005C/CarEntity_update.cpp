#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 exposes the hardware unit vector. */
register Vec unit asm("vf0");

struct Matrix { u128 x, y, z, w; };
struct State;
struct Slot { void (**vt)(Slot *, s32); };

extern "C" {
void InfTransmitter_update(void *);
void Timer_advance(f32 *, f32);
Matrix PathMotion_update(State **, const void *);
Matrix *PathMotion_getMatrix(State **);
Matrix *PathMotion_getStep(State **);
void Matrix_construct(Matrix *);
void CarEntity_updateMonkeyCar(CarEntity *);

void CarEntity_update(CarEntity *self)
{
    Timer_advance(&self->bobTime, 1.0f);
    Timer_advance(&self->time, 1.0f);
    Timer_advance(&self->f208, 1.0f);
    Timer_advance(&self->dragTime, 1.0f);
    Timer_advance(&self->hitTime, 1.0f);
    InfTransmitter_update(self->transmitter);
    if (!self->settings.monkeyCar)
        ((Slot *)&self->trigger)->vt[0]((Slot *)&self->trigger, 0);
    if (self->pathId != -1 && !self->settings.monkeyCar && self->time > 0.1f) {
        Matrix scratch = PathMotion_update((State **)self->path, self->world);
        if (self->dragTime > 0.2f) {
            *(Matrix *)self->drag = *PathMotion_getStep((State **)self->path);
        } else {
            Matrix temp;
            Matrix_construct(&temp);
            s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
            s128 y = m2c_ee_pcpyud(w, 0);
            ((Matrix *)self->drag)->y = y;
            s128 x = m2c_ee_prot3w(y);
            s128 z = m2c_ee_prot3w(x);
            /* matching device: leave the Y store before both row copies. */
            __asm__("" : "+r"(z) : : "memory");
            temp.y = y;
            ((Matrix *)self->drag)->z = z;
            /* matching device: keep W live across the temporary Y and result Z stores. */
            __asm__ volatile ("" : : "r"(w));
            ((Matrix *)self->drag)->w = w;
            ((Matrix *)self->drag)->x = x;
            temp.w = w;
            temp.x = x;
            temp.z = z;
            /* matching device: finish the temporary matrix before writing the return slot. */
            __asm__ volatile ("" : : "r"(w));
            scratch.x = x;
            scratch.y = y;
            scratch.z = z;
            scratch.w = w;
        }
        *(Matrix *)self->world = *PathMotion_getMatrix((State **)self->path);
    }
    if (self->settings.monkeyCar)
        CarEntity_updateMonkeyCar(self);
}
}
