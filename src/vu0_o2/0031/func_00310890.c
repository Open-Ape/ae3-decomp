#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the VU constant vector in the stack argument */
register Vec vz asm("vf0");
typedef struct { u8 pad[0x40]; s128 key; } Target;
typedef struct { s128 *out; u8 pad[0x10]; Target *target; u8 gap[0x58]; float value; } State;
extern float D_00635488;
void func_00276154(Target *, Vec *, int);

void func_00310890(State *self)
{
    Target *p = self->target;
    self->value = D_00635488;
    *self->out = p->key;
    Vec zero = vz;
    func_00276154(p, &zero, 0);
}
