#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* Fields inferred from the constructor and the part address passed to the helpers. */
struct Part { s32 data[5]; };
struct Obj {
    s32 a, b, c;
    Part part;
    Vec scale;
    bool flag;
    u8 pad31[0xF];
    u128 v40, v50;
};

extern "C" {
extern s32 D_00649DC4;
void func_00253E1C(Part *);
void func_00253FBC(Part *, s32, s32);
void func_002540E4(Part *, Vec, Vec, Vec, f32);
void func_00254094(Part *, f32);
void func_00254560(Part *, s32);
void func_00254280(Part *);
}

/* matching device: pack two scalar lanes for the vector constructor. */
static inline Vec pair(f32 high, f32 low) {
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

/* matching device: use the packed halves to form all four lanes. */
static inline Vec vector(f32 x, f32 y, f32 z, f32 w) {
    return __builtin_mips5900_ppacw(pair(w, z), pair(y, x));
}

extern "C" void func_004FDEF4(Obj *self) {
    /* matching device: reserve a quadword in the frame. */
    volatile Vec tmp;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    Part *p = &self->part;
    func_00253E1C(p);
    func_00253FBC(p, 0x200, D_00649DC4);

    /* matching device: construct each pair in its outgoing argument register. */
    register Vec zz asm("a1") = pair(0.0f, 0.0f);
    register Vec np asm("a3") = pair(-1.0f, 0.0f);
    register Vec po asm("a2") = pair(0.0f, 1.0f);
    Vec minusY = __builtin_mips5900_ppacw(zz, np);
    Vec plusZ = __builtin_mips5900_ppacw(po, zz);
    func_002540E4(p, __builtin_mips5900_ppacw(zz, zz), plusZ, minusY, 0.0f);
    func_00254094(p, 10.0f);
    func_00254560(p, 0);
    func_00254280(p);
    self->flag = false;
    self->scale = vector(1.0f, 1.0f, 1.0f, 1.0f);
    self->v50 = self->v40 = 0;
}
