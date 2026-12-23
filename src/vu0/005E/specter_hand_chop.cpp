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
extern f32 D_00635488;
void func_0037C0D8(const char *);
s32 func_0037F044(void *);
f32 func_0037B960(const char *, f32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00168838(f32, f32);
void func_00168968(f32, f32, f32);
Name func_0037BDC8(const char *, const char *) throw();
void func_0037F2B8(void *, const Name &, const Name &);
void func_00441F40(Matrix *);
s32 func_0037EF48(void *, const Name &, Matrix *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
Name Octaword_fromText(const char *) throw();
void EntityState_construct_base(EntityState *, const Name &);
void Timer_set(f32 *, f32);
void func_003781D0(HandDownState *, EntityState *);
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
    func_0037C0D8(D_00718B08);
    if (self->landed == 0) {
        if (!func_0037F044(self->owner->model))
            return;
        self->landed = 1;
        {
            f32 power = func_0037B960(D_00718DD8, 0.0f);
            f32 frequency = func_0037B960(D_00718DE8, 0.0f);
            f32 time = func_0037B960(D_00718DF8, 0.0f);
            f32 bank = func_0037B960(D_00718E08, 0.0f);
            func_0020C0F8(power, frequency, time, bank);
        }
        {
            f32 time = func_0037B960(D_00718E18, 0.0f);
            f32 depth = func_0037B960(D_00718E28, 0.0f);
            func_00168838(time, depth);
        }
        {
            f32 rate = D_00635488;
            f32 time = rate * func_0037B960(D_00718E38, 0.0f);
            f32 dolly = func_0037B960(D_00718E50, 0.0f);
            f32 angle = func_0037B960(D_00718E68, 0.0f);
            func_00168968(time, dolly, angle);
        }
        void *model = self->owner->model;
        func_0037F2B8(model, func_0037BDC8(D_00718E80, D_00718BC0), func_0037BDC8(D_00718DB0, D_00718BC0));
        Matrix m;
        func_00441F40(&m);
        void *current = self->owner->model;
        if (func_0037EF48(current, func_0037BDC8(D_00718DB0, D_00718BC0), &m)) {
            Vec place = origin(m);
            Name a = func_0037BDC8(D_00718E98, D_00718BC0);
            Name b = func_0037BDC8(D_00718EA8, D_00718BC0);
            Name c = func_0037BDC8(D_00718EB8, D_00718BC0);
            func_0036252C(&a, (s128)place, 64, 64, 0, 0, 0, 1.0f);
            func_0036252C(&b, (s128)place, 64, 64, 0, 0, 0, 1.0f);
            func_0036252C(&c, (s128)place, 64, 64, 0, 0, 0, 1.0f);
            func_0037C0D8(D_00718B08);
        }
    } else if (self->landed == 1) {
        Timer_advance(&self->clock, 1.0f);
        if (Timer_get(&self->clock) > 1.5f) {
            EntityState *next = new EntityState;
            EntityState_construct_base(next, Octaword_fromText(D_00718EC8));
            next->vptr = HandUpState_vtable;
            Timer_set(&next->clock, 0.0f);
            func_003781D0(self, next);
        }
    }
}
