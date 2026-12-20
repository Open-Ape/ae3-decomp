/* matching device: -mvu0-use-vf1-vf31 keeps vector calculations in VU0. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 a, b; };
struct Result { s16 index, id; };
struct Param { u8 pad[0x254]; s32 id; };
struct Model_001936D0 {
    u8 pad[0x40];
    s128 position;
    u8 pad50[0x52];
    bool flag;
    u8 padA3;
    s32 state;
};
struct Owner { u8 pad[0x10]; u8 member[4]; };

struct Matrix { s128 rows[4]; Matrix(); };

extern "C" {
void func_0020A7C8(Vec *, s32, s32, s32);
void func_0027651C(Model_001936D0 *, s32);
void *func_00271764();
void func_00371424(void *, void *, s32);
void *func_004A06CC();
void func_00277D0C(Model_001936D0 *, void *, Matrix *);
Result *func_00165578(Result *, Name *, s128);
s32 func_00190A50(Name *, s128, f32);
void func_00191860(void *, s128, s128, s32, u8);
extern const Name D_00732D60, D_006D1A80;
}

/* matching device: use vf0 for the up vector and pack each pair of scalar lanes. */
register Vec vz asm("vf0");
typedef int Words __attribute__((vector_size(16)));
static inline Vec offset(f32 w)
{
    Words xy, zw;
    /* matching device: pack the horizontal and vertical offsets. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(10.0f), "r"(0.0f));
    /* matching device: pack the homogeneous pair in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(0.0f));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Offsets inferred from model access and the two state updates. */
struct Actor_001936D0 {
    u8 pad0[0x4];
    Owner *owner;
    u8 pad8[0x20];
    Param *param;
    Model_001936D0 *model;
    u8 pad30[0x720];
    bool active, flag;
    u8 pad752[0x2];
    s32 count, extra;
};

extern "C" s32 func_001936D0(Actor_001936D0 *self)
{
    f32 scale = 1.0f;
    Matrix m;
    func_00277D0C(self->model, func_004A06CC(), &m);
    Result result;
    Name first = D_00732D60;
    func_00165578(&result, &first, m.rows[3]);
    s128 origin = self->model->position;
    Name second;
    second = D_006D1A80;
    func_00190A50(&second, origin, scale);
    func_0027651C(self->model, 0);
    self->model->flag = false;
    self->model->state = 0;
    if (self->count) {
        Vec up;
        /* matching device: the two masked operations overwrite all lanes before use. */
        asm("" : "=j"(up));
        up = __builtin_mips5900_vsub(13, vz, vz, up);
        up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
        func_00191860(self, m.rows[3], (s128)up, self->count + self->extra, 0);
    }
    Vec pos = __builtin_mips5900_vadd(15, (Vec)m.rows[3], offset(scale), (Vec)m.rows[3]);
    /* matching device: form the position pointer before setting the remaining arguments. */
    Vec *arg = &pos;
    func_0020A7C8(arg, 0, self->param->id, 0);
    self->flag = false;
    func_00371424(func_00271764(), self->owner->member, 1);
    self->active = false;
    return 0;
}
