#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

extern "C" void func_00441F40(void *matrix);

/* matching device: rows go through three access types with separate alias sets, which decides the store order. */
struct OutRow { u128 q; };
struct LocalRow { u128 q; };

struct Matrix {
    u128 row[4];
    Matrix() { func_00441F40(this); }
};

struct Object {
    u8 pad00[0x38];
    f32 size;
    u8 pad3C[0x14];
    Matrix world;
};

static inline void setRow(u128 *row, Vec v) { *row = (u128)v; }

static inline void setOutRow(u128 *row, Vec v)
{
    OutRow t;
    t.q = (u128)v;
    *(OutRow *)row = t;
}

static inline void setLocalRow(u128 *row, Vec v)
{
    LocalRow t;
    t.q = (u128)v;
    *(LocalRow *)row = t;
}

/* Returns the object's world matrix, with its three axes scaled by the object's size when asked. */
extern "C" Matrix *func_0026B5B4(Matrix *out, const Object *self, bool scaled)
{
    if (!scaled) {
        *out = self->world;
        return out;
    }
    Matrix local;
    f32 size = self->size;
    Vec x = (Vec)self->world.row[0];
    Vec y = (Vec)self->world.row[1];
    Vec z = (Vec)self->world.row[2];
    Vec sx = __builtin_mips5900_vmulf(15, x, size, x);
    Vec position = (Vec)self->world.row[3];
    setLocalRow(&local.row[3], position);
    setRow(&local.row[0], sx);
    Vec sy = __builtin_mips5900_vmulf(15, y, size, y);
    /* matching device: empty links on the last local row set the priorities of the scale and of the first product. */
    asm("" : "+m"(local.row[3]) : "j"(size));
    setRow(&local.row[1], sy);
    Vec sz = __builtin_mips5900_vmulf(15, z, size, z);
    setRow(&local.row[2], sz);
    setOutRow(&out->row[0], sx);
    setOutRow(&out->row[1], sy);
    setRow(&out->row[2], sz);
    setOutRow(&out->row[3], position);
    asm("" : "+m"(local.row[3]) : "j"(sx));
    return out;
}
