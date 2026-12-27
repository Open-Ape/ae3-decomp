/* matching device: -mvu0-use-vf1-vf31 enables the VU matrix operations. */
#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
typedef struct Source Source;
typedef struct {
    void *unused[3];
    s32 (*lookup)(Source *, s128, Matrix *);
} Methods;
struct Source { Methods *vt; };

/* The two name halves, handle and model are inferred from the offsets. */
typedef struct {
    u8 pad[0xE0];
    u128 name[2];
    u8 handle[0x10];
    u8 model[1];
} Object;

extern s128 D_00706E90;
void *entities_find(const u128 *);
void *EntityHandle_assign(void *, void *);
Source *EntityHandle_get(void *);
s32 EntityHandle_isValid(void *);
void Matrix_construct(Matrix *);
void Puppet_setPosition(void *, Vec *);
void Puppet_setDirection(void *, Vec);

/* matching device: accumulate the four rows in the VU accumulator. */
static inline Vec transform(const Matrix *matrix, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, matrix->row[0], p, 1, matrix->row[0]);
    t = __builtin_mips5900_vmaddbc(15, t, matrix->row[1], p, 2, matrix->row[1]);
    t = __builtin_mips5900_vmaddbc(15, t, matrix->row[2], p, 4, matrix->row[2]);
    return __builtin_mips5900_vmaddbc(15, t, matrix->row[3], p, 8, matrix->row[3]);
}

s32 DummyMonkeyEntity_followCarrier(Object *self)
{
    struct { Matrix matrix; Vec pos; } work;
    /* matching device: use the VU constant and keep the return value in t6. */
    register Vec unit asm("vf0");
    register s32 result asm("t6");
    s32 empty = 0;
    void *slot = self->handle;
    /* matching device: form the name from the saved object, but load its low half from a0. */
    register Object *saved asm("s1") = self;
    const u128 *name;
    asm("addiu %0,%1,224" : "=r"(name) : "r"(saved));
    s32 first = emptyNameAsm4(self->name[0]);

    /* matching device: prepare the handle between the two name tests. */
    register void *handle asm("a0") = slot;
    if (first)
        empty = emptyNameAsm4(saved->name[1]) != 0;
    result = 0;
    if (!(empty & 0xff)) {
        asm("" : "+r"(handle));
        if (!EntityHandle_isValid(handle)) {
            EntityHandle_assign(slot, entities_find(name));
            if (!EntityHandle_isValid(slot))
                return 0;
        }

        Matrix_construct(&work.matrix);
        Source *source = EntityHandle_get(slot);
        s32 ok = source->vt->lookup(source, D_00706E90, &work.matrix);
        /* matching device: release t6 when forming the position argument. */
        register Vec *point asm("a1") = &work.pos;
        asm("" : "+r"(point) : : "t6");
        result = 0;
        if (ok & 0xff) {
            void *model = saved->model;
            work.pos = transform(&work.matrix, unit);
            Puppet_setPosition(model, point);
            /* matching device: keep the object separate from the model through the call. */
            asm("" : : "r"(saved));

            /* matching device: reserve a vector and define all lanes with XYW and Z writes. */
            Vec axis;
            asm("" : "=j"(axis));
            axis = __builtin_mips5900_vsub(11, unit, unit, axis);
            axis = __builtin_mips5900_vaddbc(4, unit, unit, 8, axis);
            Puppet_setDirection(model, transform(&work.matrix, axis));
            result = 1;
        }
    }
    return result;
}
