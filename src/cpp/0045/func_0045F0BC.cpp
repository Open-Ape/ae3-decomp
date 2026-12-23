#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the state dispatch and the fourth row of the transform. */
struct Object { u8 pad[0x58]; s32 state; u8 gap[0x84]; void *handle; };
struct Matrix { s128 row[4]; };
struct Name { s128 part[2]; };

extern "C" {
extern const char D_006BC7F0[], D_006BC800[], D_006BC808[], D_006BC818[];
s32 func_0010F894(void *);
Matrix func_00105710(s32, const char *);
Name Octaword_fromText(const char *);
void *getPlayer();
void *ReturnBulletEntity_create(const Name *, const char *, s128, s128, Object *, void *);

/* matching device: inline the shared setup with a signed X lane for each case. */
static inline void Spawn(Object *self, s128 position, f32 x)
{
    f32 zero = 0.0f;
    const char *label = D_006BC800;
    /* matching device: prepare the zero lane with the name address. */
    asm("" : "+r"(label) : "r"(zero));
    s128 direction = Pack(x, zero, zero, zero);
    Name name = Octaword_fromText(label);
    ReturnBulletEntity_create(&name, D_006BC808, position, direction, self, getPlayer());
}

void func_0045F0BC(Object *self)
{
    switch (self->state) {
    case 4: {
        s128 position = func_00105710(func_0010F894(self->handle), D_006BC818).row[3];
        Spawn(self, position, 1.0f);
        break;
    }
    case 6: {
        s128 position = func_00105710(func_0010F894(self->handle), D_006BC7F0).row[3];
        Spawn(self, position, -1.0f);
        break;
    }
    }
}
}
