/* The ring of the gadgets in the pause menu, see pause.cpp.
 * matching device: this function needs -fforce-addr, which reads the members of a gadget through one pointer. */
#include "game/menus/pause.h"

typedef int v4si __attribute__((vector_size(16)));

extern "C" {
void Model_setPosition(MenuModel *, f32 x, f32 y, f32 z);       /* its position */
void Model_setRotation(MenuModel *, f32 x, f32 y, f32 z);       /* its rotation */
void Model_setScale(MenuModel *, f32 x, f32 y, f32 z);       /* its size */
void Model_setTint(MenuModel *, u128 color, f32 amount);    /* mixes in a color */
void Model_enableTint(MenuModel *, s32);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline u128 packVector(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the numbers in pairs. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Places the models and turns the ring. `size` is the opacity of the page: the models grow, and the ring winds up by half a turn,
 * as the page comes. The chosen model moves up and down faster than the others and has its full color, the others are
 * darker. */
void GadgetRing_update(GadgetRing *self, f32 size, f32 unused)
{
    s32 i;

    if (size <= 0.0f) {
        for (i = 0; i < GADGETS; i++)
            self->models[i]->show(0);
        self->remoteControl->show(0);
        return;
    }
    for (i = 0; i < GADGETS; i++)
        self->models[i]->show(1);
    self->remoteControl->show(1);
    if (self->owned[PAUSE_CAR] == ITEM_LOCKED)
        self->remoteControl->show(0);

    for (i = 0; i < GADGETS; i++) {
        f32 angle = self->angle[i] + (3.14f - size * 3.14f);
        f32 x = -fastSin(angle) * size * 28.0f;
        f32 turn = angle + 6.28f;
        /* matching device: the number gets its name here to keep the order of the constants that follow. */
        f32 rise = 2.0f;
        if (turn >= 3.14f)
            turn -= 6.28f;
        f32 y = fastSin(turn) * size * 12.0f;
        f32 lift = fastCos(turn) * size * 10.0f;
        turn = angle + 3.14f + 0.785f;
        if (turn >= 3.14f)
            turn -= 6.28f;
        f32 depth = fastCos(turn) * size * 280.0f;
        f32 bob;
        if (i == self->chosen) {
            bob = fastSin(self->floating[i]) * size * 0.8f;
            f32 now = self->floating[i];
            if (now >= 3.14f)
                self->floating[i] = now - 3.14f;
            else
                self->floating[i] = now + 0.12f;
        } else {
            bob = fastSin(self->floating[i]) * size * 0.4f;
            f32 now = self->floating[i];
            if (now >= 3.14f)
                self->floating[i] = now - 3.14f;
            else
                self->floating[i] = now + 0.04f;
        }
        f32 left = x + lift;
        y += lift;
        f32 back = 600.0f - depth;
        Model_setPosition(self->models[i], left + 32.0f, y + bob - rise, back);
        Model_setScale(self->models[i], size, size, size);
        Model_setRotation(self->models[i], 0.0f, 3.14f, 0.0f);
        if (i == PAUSE_CAR) {
            Model_setPosition(self->remoteControl, left + 40.0f, y - 3.0f + bob, back);
            Model_setRotation(self->remoteControl, 0.0f, 3.14f, 0.0f);
            Model_setScale(self->remoteControl, size, size, size);
        }
        if (self->owned[i] == ITEM_LOCKED)
            Model_setScale(self->models[i], size * 4.0f, size * 4.0f, size * 4.0f);
        if (i == self->chosen) {
            self->shade[i] -= 0.08f;
            if (self->shade[i] <= 0.0f)
                self->shade[i] = 0.0f;
        } else {
            self->shade[i] += 0.08f;
            if (self->shade[i] >= 0.6f)
                self->shade[i] = 0.6f;
        }
        Model_setTint(self->models[i], packVector(0.0f, 0.0f, 0.0f, 0.5f), self->shade[i]);
        Model_enableTint(self->models[i], 1);
    }

    for (i = 0; i < GADGETS; i++) {
        /* Half turns are added until both angles are positive. A whole turn would be right; it works because the steps are
         * short. */
        f32 from = self->angle[i];
        f32 to = self->target[i];
        f32 delta;
        while (from < 0.0f) {
            from += 3.14f;
            to += 3.14f;
        }
        while (to < 0.0f) {
            to += 3.14f;
            from += 3.14f;
        }
        /* Takes the target that lies in the direction of the turn, then goes three tenths of the way. */
        if (self->turnsLeft) {
            while (to < from)
                to += 3.14f;
            while ((delta = to - from) > 3.14f)
                to -= 3.14f;
            from = self->angle[i] + delta * 0.3f;
            self->angle[i] = from;
        } else {
            while (from < to)
                to -= 3.14f;
            while ((delta = from - to) > 3.14f)
                to += 3.14f;
            from = self->angle[i] - delta * 0.3f;
            self->angle[i] = from;
        }
    }
    if (self->isTurning) {
        self->isTurning = false;
        self->delay = 4;
    }
}
