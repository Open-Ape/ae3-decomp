#include "common.h"
#include "game/enemies/enemy_Attack.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Task {
    virtual void start();
    virtual void update();
    virtual void finish();
};
extern "C" void Puppet_setUp(void *, u128);

/* Tells the listener, if there is one, that the attack is cancelled, sets the puppet upright again and accepts the
 * cancellation. */
extern "C" int enemy_Attack_tryCancel(enemy_Attack *self)
{
    if (self->task)
        ((Task *)self->task)->finish();
    Vec up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    Puppet_setUp(self->actor, (u128)up);
    return 1;
}
