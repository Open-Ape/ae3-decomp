#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 exposes the hardware unit vector. */
register Vec unit asm("vf0");

struct Matrix { u128 x, y, z, w; };
struct State;
struct Slot { void (**vt)(Slot *, s32); };
/* Layout inferred from the five timer updates and the matrix getters. */
struct Controller {
    u8 pad0[0x5C];
    Slot slot;
    u8 pad60[0x148 - 0x60];
    u8 active;
    u8 pad149[0x200 - 0x149];
    s32 id;
    f32 time, timer208;
    u8 pad20C[4];
    Matrix base, result;
    f32 elapsed;
    State **state;
    u8 pad298[0x30C - 0x298];
    f32 timer30C;
    u8 pad310[4];
    f32 timer314;
    u8 pad318[0x3B0 - 0x318];
    u8 data[1];
};

extern "C" {
void func_00377EE8(void *);
void func_0037A738(f32 *, f32);
Matrix func_0037F978(State **, const void *);
Matrix *func_0037FF04(State **);
Matrix *func_0037FF10(State **);
void func_00441F40(Matrix *);
void func_005CCF30(Controller *);

void func_005CCA4C(Controller *self)
{
    func_0037A738(&self->timer314, 1.0f);
    func_0037A738(&self->time, 1.0f);
    func_0037A738(&self->timer208, 1.0f);
    func_0037A738(&self->elapsed, 1.0f);
    func_0037A738(&self->timer30C, 1.0f);
    func_00377EE8(self->data);
    if (!self->active)
        self->slot.vt[0](&self->slot, 0);
    if (self->id != -1 && !self->active && self->time > 0.1f) {
        Matrix scratch = func_0037F978(self->state, &self->base);
        if (self->elapsed > 0.2f) {
            self->result = *func_0037FF10(self->state);
        } else {
            Matrix temp;
            func_00441F40(&temp);
            s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
            s128 y = m2c_ee_pcpyud(w, 0);
            self->result.y = y;
            s128 x = m2c_ee_prot3w(y);
            s128 z = m2c_ee_prot3w(x);
            /* matching device: leave the Y store before both row copies. */
            __asm__("" : "+r"(z) : : "memory");
            temp.y = y;
            self->result.z = z;
            /* matching device: keep W live across the temporary Y and result Z stores. */
            __asm__ volatile ("" : : "r"(w));
            self->result.w = w;
            self->result.x = x;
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
        self->base = *func_0037FF04(self->state);
    }
    if (self->active)
        func_005CCF30(self);
}
}
