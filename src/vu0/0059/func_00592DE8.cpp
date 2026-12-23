#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));


struct Transform {
    char pad[0xE0];
    v4sf direction;
    char gap[0x490];
    v4sf position;
};
struct Timer {
    char pad[0x20];
    Transform *transform;
    char gap[0x144];
    void *target;
    int count;
};
extern "C" void BulletEntity_mgc_wave_create(void *, v4sf, v4sf);

extern "C" int func_00592DE8(Timer *self)
{
    Transform *m = self->transform;
    if (--self->count == 0) {
        v4sf d = m->direction;
        v4sf delta = __builtin_mips5900_vmulf(15, d, 6.0f, d);
        v4sf p = __builtin_mips5900_vadd(15, m->position, delta, delta);
        BulletEntity_mgc_wave_create(self->target, p, d);
    }
    return 0;
}
