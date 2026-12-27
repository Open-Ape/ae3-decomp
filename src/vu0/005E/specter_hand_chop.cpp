#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the matrix product. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the homogeneous origin. */
register Vec unit asm("vf0");
typedef unsigned int size_t;

struct Name { u128 lo, hi; };
struct Matrix { Vec r[4]; };
struct Owner {
    u8 pad[0x170];
    void *model;
};
struct EntityState {
    void *vptr;
    u8 pad[0x10];
    Owner *owner;
    u8 pad18[0x28];
    f32 clock;
    u8 end[0xC];
};
struct HandDownState {
    u8 pad[0x14];
    Owner *owner;
    u8 pad18[0x28];
    u8 landed;
    f32 clock;
};

extern "C" {
extern const char D_00718B08[], D_00718BC0[], D_00718DB0[], D_00718DD8[], D_00718DE8[], D_00718DF8[], D_00718E08[],
    D_00718E18[], D_00718E28[], D_00718E38[], D_00718E50[], D_00718E68[], D_00718E80[], D_00718E98[], D_00718EA8[],
    D_00718EB8[], D_00718EC8[];
extern char HandUpState_vtable[];
extern f32 game_pictureTime;
void luaParam_setNamespace(const char *);
s32 EntityModel_isMotionFinished(void *);
f32 luaParam_getNumber(const char *, f32);
void cameras_shake(f32, f32, f32, f32);
void screenGhost_start(f32, f32);
void cameraPunch_start(f32, f32, f32);
Name luaParam_getName(const char *, const char *) throw();
void EntityModel_startEffectAtMark(void *, const Name &, const Name &);
void Matrix_construct(Matrix *);
s32 EntityModel_getMarkMatrix(void *, const Name &, Matrix *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
Name Octaword_fromText(const char *) throw();
void EntityState_construct_base(EntityState *, const Name &);
void Timer_set(f32 *, f32);
void EntityState_changeTo(HandDownState *, EntityState *);
}

static inline Vec origin(const Matrix &m)
{
    /* matching device: reuse vf1 for each successive matrix row. */
    register Vec col asm("vf1") = m.r[0];
    Vec sum = __builtin_mips5900_vmulbc(15, col, unit, 1, col);
    col = m.r[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, col, unit, 2, sum);
    col = m.r[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, col, unit, 4, sum);
    col = m.r[3];
    Vec pos = __builtin_mips5900_vmaddbc(15, sum, col, unit, 8, col);
    /* matching device: preserve the last row until the product is ready. */
    __asm__("" : "+j"(pos) : "j"(col));
    return pos;
}

extern "C" void HandDownState_onUpdate(HandDownState *self)
{
    luaParam_setNamespace(D_00718B08);
    if (self->landed == 0) {
        if (!EntityModel_isMotionFinished(self->owner->model))
            return;
        self->landed = 1;
        {
            f32 power = luaParam_getNumber(D_00718DD8, 0.0f);
            f32 frequency = luaParam_getNumber(D_00718DE8, 0.0f);
            f32 time = luaParam_getNumber(D_00718DF8, 0.0f);
            f32 bank = luaParam_getNumber(D_00718E08, 0.0f);
            cameras_shake(power, frequency, time, bank);
        }
        {
            f32 time = luaParam_getNumber(D_00718E18, 0.0f);
            f32 depth = luaParam_getNumber(D_00718E28, 0.0f);
            screenGhost_start(time, depth);
        }
        {
            f32 rate = game_pictureTime;
            f32 time = rate * luaParam_getNumber(D_00718E38, 0.0f);
            f32 dolly = luaParam_getNumber(D_00718E50, 0.0f);
            f32 angle = luaParam_getNumber(D_00718E68, 0.0f);
            cameraPunch_start(time, dolly, angle);
        }
        void *model = self->owner->model;
        EntityModel_startEffectAtMark(model, luaParam_getName(D_00718E80, D_00718BC0), luaParam_getName(D_00718DB0, D_00718BC0));
        Matrix m;
        Matrix_construct(&m);
        void *current = self->owner->model;
        if (EntityModel_getMarkMatrix(current, luaParam_getName(D_00718DB0, D_00718BC0), &m)) {
            Vec place = origin(m);
            Name a = luaParam_getName(D_00718E98, D_00718BC0);
            Name b = luaParam_getName(D_00718EA8, D_00718BC0);
            Name c = luaParam_getName(D_00718EB8, D_00718BC0);
            sound_playAt(&a, (s128)place, 64, 64, 0, 0, 0, 1.0f);
            sound_playAt(&b, (s128)place, 64, 64, 0, 0, 0, 1.0f);
            sound_playAt(&c, (s128)place, 64, 64, 0, 0, 0, 1.0f);
            luaParam_setNamespace(D_00718B08);
        }
    } else if (self->landed == 1) {
        Timer_advance(&self->clock, 1.0f);
        if (Timer_get(&self->clock) > 1.5f) {
            EntityState *next = new EntityState;
            EntityState_construct_base(next, Octaword_fromText(D_00718EC8));
            next->vptr = HandUpState_vtable;
            Timer_set(&next->clock, 0.0f);
            EntityState_changeTo(self, next);
        }
    }
}
