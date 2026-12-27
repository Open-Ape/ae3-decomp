#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the VU constant vector in the stack argument */
register Vec vz asm("vf0");
typedef struct { u8 pad[0x40]; s128 key; } Target;
typedef struct { s128 *out; u8 pad[0x10]; Target *target; u8 gap[0x58]; float value; } State;
extern float game_pictureTime;
void Puppet_setOffset(Target *, Vec *, int);

void monkeyBody_beginUpdate(State *self)
{
    Target *p = self->target;
    self->value = game_pictureTime;
    *self->out = p->key;
    Vec zero = vz;
    Puppet_setOffset(p, &zero, 0);
}
