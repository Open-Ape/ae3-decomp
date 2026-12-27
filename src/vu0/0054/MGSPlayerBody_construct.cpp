/* Constructor body of a large actor: clears its state, registers its named parts and effects, and creates its two
   attached model nodes. Field names and layouts are provisional. */
#include "m2c_ee_packed.h"

/* A 32-byte name, copied as two quadwords. */
struct Name {
    s128 half[2];
    Name(s128 a, s128 b) { half[0] = a; half[1] = b; }
    Name(const Name &o) { half[0] = o.half[0]; half[1] = o.half[1]; }
};
struct Node { u8 pad[0x30]; u8 active; };
enum Phase { PNONE = -1, PONE };
struct Actor {
    u8 pad0[0x80];
    s128 scale;
    u8 pad90[0x1D], bAD, padAE[2];
    f32 fB0;
    u8 padB4[0x180 - 0xB4];
    u8 matrix[0x40];
    s16 h1C0, h1C2;
    s32 w1C4;
    u8 pad1C8[8], items[4][6];
    u8 pad1E8[0x230 - 0x1E8];
    s128 q230, q240;
    u8 pad250[0x370 - 0x250];
    s128 q370, q380;
    u8 pad390[0x3E0 - 0x390], part[0x2A0];
    s128 rows[4];
    u8 pad6C0[0x10];
    f32 f6D0;
    u8 pad6D4[8];
    s32 w6DC, w6E0, w6E4, w6E8;
    s16 h6EC, h6EE, h6F0;
    u8 pad6F2[6];
    s32 w6F8, w6FC, w700, w704, w708, w70C;
    u8 pad710[4];
    s32 w714;
    u8 b718, pad719[0xF];
    f32 f728;
    u8 pad72C[0x10];
    f32 f73C;
    u8 pad740[4];
    f32 f744;
    u8 pad748[8];
#ifndef VERSION_SCPS_15096
    f32 f750; /* not in the Japanese version; the scale of a step in src/vu0_nzd/002D/movement_states.cpp */
#endif
    u8 b754, b755, b756, b757;
#ifndef VERSION_SCPS_15096
    u8 b758;  /* not in the Japanese version; the active flag in movement_states.cpp */
#endif
    Node *first, *second;
    u8 pad764[4];
    void *w768;
    s32 w76C, w770, w774, w778;
    s16 h77C, h77E;
    Phase w780;
};

extern "C" {
extern const Name D_00700520, D_00700540, D_00700560, D_00700580, D_007005A0, D_007005C0, D_007005E0;
extern const Name D_00700600, D_00700620, D_00700640, D_00700660, D_00700680, D_007006A0, D_007006C0;
extern const Name D_007006E0, D_00700700, D_00700720, D_00700740, D_00700760, D_00700780, D_007007A0;
extern const Name D_007007C0, D_007007E0, D_00700800, D_00700820, D_00700840, D_00700860, D_00700880;
extern s32 D_00693A4C;
void Puppet_construct(Actor *, void *, s128, s128, const Name *, const Name *);
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
void MGSPlayerSlot_init(void *, s32);
/* matching device: the names below are declared by value, which passes the address of a copy; the definitions take an
   address or a plain word. */
void Puppet_addShapes(Actor *, Name);
s32 Puppet_attachModel(Actor *, Name);
void Puppet_createSimulations(Actor *);
u32 Puppet_setShadowMark(Actor *, Name);
s32 Puppet_showAttached(Actor *, Name, s32);
void *getSceneManager();
s32 SceneManager_find(void *, Name);
void *Puppet_getMatrix(Actor *);
Node *Scene_createModel(s32, Name, void *, s32);
/* Returns a value, as in its definition. That matters here: a void prototype changes the order of the stores. */
s32 Model_attach(Node *, Name);
s32 Model_showAttached(Node *, Name, s32);
void *getShapeFiles();
s32 ShapeFiles_applyTo(void *, Name, Node *);
void *_Znwj(unsigned);
void MGSFootSteps_construct(void *, Actor *);
void MGSPlayerBody_construct(Actor *self, void *owner, s128 position, s128 direction, const Name *key, const Name *motion);
}

typedef m2c_ee_v4si Words;
/* matching device: pack each pair of float lanes separately, low pair first. */
static inline s128 PackA(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}
/* matching device: the same with the high pair first. */
static inline s128 PackB(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}
/* matching device: a countdown whose body is empty. */
static inline void Count(s32 n) { for (;;) if (--n == -1) break; }

void MGSPlayerBody_construct(Actor *self, void *owner, s128 position, s128 direction, const Name *key, const Name *motion)
{
    Puppet_construct(self, owner, position, direction, key, motion);
    Matrix_construct(self->matrix);
    self->h1C0 = -1;
    self->h1C2 = -1;
    self->w1C4 = -1;
    Count(3); Count(2); Count(3);
    boss_HitHistory_construct(self->part);
    self->h77C = -1;
    self->h77E = -1;
    self->h6EE = 0;
    self->w6E4 = 0;
    self->w6DC = 0;
    self->w6E0 = 0;
    self->w6E8 = 0;
    self->h6EC = 0;
    self->h6F0 = 1;
    /* matching device: one named zero shared by the vectors below. */
    f32 zero = 0.0f;
    self->w6F8 = 0;
    self->w6FC = 0;
    f32 unit = 1.0f;
    self->f6D0 = -1.0f;
    self->w708 = 0;
    self->q380 = PackA(zero, zero, zero, zero);
    self->w714 = -1;
    self->w774 = 0;
    self->w700 = 14;
    self->w76C = 0;
    self->f728 = -1.0f;
    self->w780 = PNONE;
    self->f744 = 0.0f;
    self->w704 = 1;
    self->b718 = 0;
    self->q370 = PackA(zero, zero, 1.0f, zero);
    self->b754 = 0;
    self->f73C = zero;
    self->b755 = 0;
    self->b756 = 0;
    self->b757 = 0;
#ifndef VERSION_SCPS_15096
    self->b758 = 0;
#endif
    self->w770 = 0;
    self->w778 = 0;
    self->q240 = PackB(zero, zero, zero, zero);
    self->q230 = PackB(zero, zero, zero, zero);
    for (s32 i = 0; i < 4; ++i)
        MGSPlayerSlot_init(self->items[i], i);
    Puppet_addShapes(self, D_00700520);
    Puppet_attachModel(self, D_00700540);
    if (D_00693A4C & 2) {
        Puppet_attachModel(self, D_00700560);
    } else {
        Puppet_attachModel(self, D_00700580);
        Puppet_attachModel(self, D_007005A0);
    }
#ifndef VERSION_SCPS_15096
    /* matching device: read here already and kept in a register; only the last store uses it. */
    f32 one = 1.0f;
#endif
    Puppet_attachModel(self, D_007005C0);
    Puppet_attachModel(self, D_007005E0);
    Puppet_attachModel(self, D_00700600);
    Puppet_attachModel(self, D_00700620);
    Puppet_attachModel(self, D_00700640);
    Puppet_createSimulations(self);
    Puppet_setShadowMark(self, D_00700660);
    {
        self->scale = PackA(1.1f, 1.1f, 1.1f, 1.0f);
        /* matching device: read both halves of the name before the flag stores. */
        const Name &from = D_00700680;
        /* matching device: fixed register for the first half, so both reads stay ahead of the flags. Only the Japanese
           version needs it. */
        register s128 low asm("t5") = from.half[0];
        s128 high = from.half[1];
        self->fB0 = 5.0f;
        self->bAD = 1;
        Puppet_showAttached(self, Name(low, high), 0);
    }
    Puppet_showAttached(self, D_007006A0, 0);
    Puppet_showAttached(self, D_007006C0, 0);
    Puppet_showAttached(self, D_007006E0, 0);
    s32 model = SceneManager_find(getSceneManager(), D_00700700);
    self->first = Scene_createModel(model, D_00700720, Puppet_getMatrix(self), 0);
    Model_attach(self->first, D_00700740);
    Model_attach(self->first, D_00700760);
    Model_attach(self->first, D_00700780);
    Model_attach(self->first, D_007007A0);
    Model_showAttached(self->first, D_007007C0, 0);
    Model_showAttached(self->first, D_007007E0, 0);
    Model_showAttached(self->first, D_00700800, 0);
    Model_showAttached(self->first, D_00700820, 0);
    ShapeFiles_applyTo(getShapeFiles(), D_00700840, self->first);
    self->second = Scene_createModel(model, D_00700860, Puppet_getMatrix(self), 0);
    self->second->active = 0;
    ShapeFiles_applyTo(getShapeFiles(), D_00700880, self->second);
    self->w70C = 0xA;
    void *extra = _Znwj(0x18);
    MGSFootSteps_construct(extra, self);
    self->w768 = extra;
    self->rows[0] = 0;
    self->rows[1] = 0;
    self->rows[2] = 0;
    self->rows[3] = 0;
#ifndef VERSION_SCPS_15096
    self->f750 = one;
#endif
}
