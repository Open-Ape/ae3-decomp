/* A part of src/game/menus/monkey_book.cpp that matches only with another option of the compiler (see build.flags). */
#include "game/menus/monkey_book.h"
#include "mmi.h"

struct Model {
    u8 pad00[0x80];
    simd::Vector scale;             /* 0x80 */
};

extern "C" {
void Puppet_setPosition(Model *, const simd::Vector *position);
void Puppet_setDirection(Model *, u128 direction);
s32 Puppet_setMotion(Model *, const simd::Octaword &motion, u8, u32, f32);     /* begins a motion */
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);

/* Puts a model to its place. playsMotion: it also begins its motion, if the text names one. */
void BookPlacement_applyToModel(BookPlacement *self, Model *model, u8 playsMotion)
{
    Puppet_setPosition(model, &self->position);
    model->scale = self->scale;
    Puppet_setDirection(model, self->direction);
    /* matching device: nothing is moved over the call. */
    asm volatile("" : : : "memory");
    if (playsMotion) {
        s32 isEmpty;
        /* matching device: the 0 is made in t6 first. */
        register s32 no asm("t6") = 0;
        asm("" : "+r"(no));
        isEmpty = no;
        if (EQ128_ZERO(self->motion.lo) != 0)
            isEmpty = (EQ128_ZERO(self->motion.hi) != 0) & 0xFF;
        if ((u8)isEmpty == 0) {
            if (Puppet_setMotion(model, self->motion, 0, 0, 0.0f))
                Puppet_applyMotions(model);
            Puppet_getMotionLength(model, 0, 0);
        }
    }
}

}
