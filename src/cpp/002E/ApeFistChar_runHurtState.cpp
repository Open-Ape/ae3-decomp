#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

/* The out-of-line element accessor is simd_Vector_get. */
inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: use t5 for the byte offset, already zero on this path. */
    register s32 shift asm("t5") = i * 4;
    /* matching device: preserve the three nops before the variable shift. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(shift), "r"(p->q));
    f32 f;
    /* matching device: extract the low word without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Name { u128 a, b; };

/* The entry stride is 0xC0. Only fields used here are named. */
struct Entry {
    u8 pad0[0x94];
    f32 limit;
    u8 pad98[0xC0 - 0x98];
};

struct Sub {
    u8 pad[0x100];
    f32 f100;
};

struct Range {
    u8 pad[0x70];
    f32 r70;
};

struct Owner {
    u8 pad[0x2D1C];
    f32 f2D1C;
};

struct Obj {
    u8 pad0[0x238];
    s32 h238;
    u8 pad23C[4];
    f32 f240;
    u8 pad244[0xC];
    Sub *p250;
    f32 f254;
    u8 pad258[8];
    Vec4 v260;
    u8 pad270[0x20];
    Owner *p290;
    u8 pad294[0x10];
    s32 idx2A4;
    u8 pad2A8[0x18];
    Range *p2C0;
    u8 pad2C4[0x2D30 - 0x2C4];
    u8 b2D30;
};

extern "C" {
extern Entry D_00694830[];
extern char D_00701CC8[];
s32 Task_getStep(void *);
void Task_nextStep(void *);
void ApeFistChar_startMotionOnce(Obj *, Entry *);
void ApeFistChar_setLampColor(Obj *, s32);
void ApeFistChar_changeState(Obj *, s32, void *);
void ApeFistChar_move(Obj *);
void ApeFistChar_updateModel(Obj *);
void effects_playFocusLines(void);
void Octaword_fromText(Name *, const char *);
void vibration_play(s32, Name *, f32, f32);
void ApeFistChar_runHurtState(Obj *self, void *arg1);
}

/* State 7: the fighter was hit and plays the damage motion that fits the attack; without health it falls down instead. */
void ApeFistChar_runHurtState(Obj *self, void *arg1)
{
    switch (Task_getStep(arg1)) {
    case 0:
        if (self->f240 <= 0.0f) {
            ApeFistChar_changeState(self, 8, arg1);
            ApeFistChar_updateModel(self);
            effects_playFocusLines();
            return;
        }
        if (self->b2D30 != 0) {
            Name n;
            Octaword_fromText(&n, D_00701CC8);
            vibration_play(self->h238, &n, 1.0f, 1.0f);
        }
        ApeFistChar_setLampColor(self, 2);
        ApeFistChar_startMotionOnce(self, &D_00694830[self->idx2A4]);
        Task_nextStep(arg1);
        break;
    case 1: {
        /* matching device: keep idx in t5 across its uses. */
        register s32 idx asm("t5") = self->idx2A4;

        /* matching device: retain the byte stride in t7. */
        register s32 off asm("t7") = idx * sizeof(Entry);
        Entry *base = D_00694830;
        /* matching device: keep the original index through the scaled offset. */
        asm("" : "+r"(idx) : "r"(off));
        f32 limit = ((Entry *)((u8 *)base + off))->limit;
        if (idx == 0) {
            /* matching device: keep the zero index live while computing the result in t3. */
            register bool out asm("t3") = self->p2C0->r70 <= self->v260[0] ||
                                          self->v260[0] <= -self->p2C0->r70;
            asm("" : "+r"(out) : "r"(idx));
            /* matching device: mask the comparison into t7 for the branch. */
            register s32 test asm("t7") = (u8)out;
            if (test)
                limit -= self->p290->f2D1C * 0.5f;
        }
        if (limit <= self->p250->f100 / self->f254) {
            ApeFistChar_changeState(self, -1, arg1);
            ApeFistChar_setLampColor(self, 0);
        }
        break;
    }
    }
    ApeFistChar_move(self);
    ApeFistChar_updateModel(self);
}
