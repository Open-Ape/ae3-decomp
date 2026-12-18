/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-strict-aliasing for this instruction order. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, s32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

typedef struct { u128 rows[4]; } Matrix;
/* The owner, time range and transform fields are inferred from their uses. */
typedef struct {
    s32 field0;
    void *owner;
    s32 field8;
    f32 start, end;
    u8 pad[12];
    u128 rows[4];
    u128 offset;
    u8 pad70[16];
    s32 flag;
} State;
f32 func_00276580(void *);
Matrix *func_00275FF8(void *);
void func_00277E6C(Matrix *, void *, const void *);
s32 *func_004A06CC(void);

void func_0017F618(State *self, s32 flag, u8 adjust, f32 start, f32 end)
{
    /* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    Matrix *src;
    /* matching device: keep the destination across the duration query. */
    register f32 *p asm("s1") = &self->start;
    /* matching device: hold the member address in its saved register. */
    __asm__("" : "+r"(p));
    /* matching device: keep a working copy in the FPU beside the saved start time. */
    f32 time = start;
    asm("" : "+f"(time));
    self->flag = flag;
    if (!flag)
        time = func_00276580(self->owner) + start;
    /* matching device: join both paths before the one store to start. */
    asm("" : "+f"(time));
    *p = time;
    self->end = end;
    src = func_00275FF8(self->owner);
    self->rows[0] = src->rows[0];
    self->rows[1] = src->rows[1];
    self->rows[2] = src->rows[2];
    self->rows[3] = src->rows[3];
    if (adjust) {
        Matrix m;
        s32 height;
        Vec d;
        func_00277E6C(&m, self->owner, func_004A06CC());
        d = __builtin_mips5900_vsub(15, (Vec)m.rows[3], (Vec)self->rows[3], (Vec)self->rows[3]);
        Words rotated = __builtin_mips5900_prot3w((Words)d);
        /* matching device: get the rotated low word. */
        __asm__("sll %0,%1,0" : "=r"(height) : "r"(rotated));
        self->offset = SetY((u128)z, height);
    }
    /* matching device: store the last row directly from vf0. */
    *(Vec *)&self->rows[3] = z;
}
