#include "common.h"

/* Sound object setup: copies the 0x60-byte parameter block, clears the state fields, takes a new id
   (sound_getStopCount), then either opens a stream (Sg2Sep_play, flagC == 0) or starts a one-shot voice
   (sdpr2_play); an optional fade block (p50) is moved into a new 16-byte object.
   Notes for the match:
   - Name is two 16-byte aligned vectors of s32, zeroed by value-initialisation (a(), b()). `Name z;` builds a dead
     zero temporary on the stack (the sq zero to sp+0 / sp+0x10) that is then copied into nA0; because its stores
     carry an s32-vector alias set they stay ordered against the s32 field stores, as in retail.
   - xC0 is stored through an s32 lvalue from a pointer global (D_00647A60 compared with iC0 in SoundEffect_update).
   - The empty `while (0) {}` leaves a LOOP_BEG/LOOP_END note pair, which GCC 3.2's scheduler treats as a barrier;
     without it sched2 hoists the nA0 / x60 stores above the x79/xC4/x70 byte stores. */

struct Vec { s32 x, y, z, w; } __attribute__((aligned(16)));
struct Name {
    Vec a, b;
    Name() : a(), b() {}
};

typedef unsigned int size_t;
extern "C" void *operator_new(size_t size) throw();

struct Fade {
    bool on;
    f32 f4;
    f32 f8;
    s32 iC;
    static void *operator new(size_t n) { return operator_new(n); }
    Fade() { on = true; f4 = 20.0f; f8 = 500.0f; iC = 0; }
};

struct Params {
    s32 a0, a4, a8;
    u8 flagC;
    u128 n10;
    s32 x20;
    s32 x24;
    u8 pad28[0x50 - 0x28];
    Fade *p50;
    s32 x54, x58;
    u8 flag5C;
};

struct Obj {
    Params prm;
    s32 x60;
    s32 x64, x68, x6C;
    u8 x70;
    s32 x74;
    u8 x78, x79;
    s32 x7C;
    u8 x80;
    s32 x84, x88;
    Fade *p8C;
    s32 x90;
    s32 pad94, pad98, pad9C;
    Name nA0;
    s32 xC0;
    u8 xC4;
};

extern "C" {
extern void *D_00647A60;
extern s32 D_00697D40;
extern s32 D_00697D44;
s32 sound_getStopCount(void) throw();
s32 Sg2Sep_play(s32 a, s32 b, s32 c, s32 d) throw();
s32 sh_isValid(s32 a) throw();
s32 Sg2Sep_enableEndTimeout(s32 a) throw();
void SoundEffect_setVolume(Obj *self, s32 v) throw();
s32 sound_getDirectionAngle(u128 n) throw();
s32 sdpr2_play(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) throw();
s32 sdpr2_stopModule(s32 a, s32 b) throw();
}

/* Makes the object of one playing sound effect and starts it: sounds with a place through the 3D library, all others
 * directly. */
extern "C" void SoundEffect_construct(Obj *self, Params *src)
{
    self->prm = *src;
    self->x68 = 0;
    self->x6C = 0;
    self->p8C = 0;
    self->x90 = sound_getStopCount();
    Name z;
    self->x64 = 0x7F;
    self->xC0 = (s32)D_00647A60;
    self->x79 = 1;
    while (0) {}
    self->xC4 = 0;
    self->x70 = 0;
    self->nA0 = z;
    self->x60 = 0;
    self->x74 = 0;
    self->x88 = 0;
    self->x78 = 0;
    self->x7C = 0;
    self->x80 = 0;
    self->x84 = 0;
    if (self->prm.flagC == 0) {
        self->x68 = Sg2Sep_play(self->prm.a0, self->prm.a4, self->prm.a8, 0);
        if (sh_isValid(self->x68)) {
            Sg2Sep_enableEndTimeout(self->x68);
        }
        D_00697D44++;
        SoundEffect_setVolume(self, 0x7F);
    } else {
        if (self->prm.flag5C && self->prm.x24 < 2) {
            self->prm.x24 = 1;
        }
        self->x6C = sdpr2_play(1, self->prm.a0, self->prm.a4, self->prm.a8, self->prm.x24,
                                  sound_getDirectionAngle(self->prm.n10), 0x40);
        if (self->x6C == -1) {
            sdpr2_stopModule(1, 1);
        }
    }
    if (self->prm.p50) {
        self->p8C = new Fade;
        *self->p8C = *self->prm.p50;
        self->prm.p50 = 0;
    }
    D_00697D40++;
}
