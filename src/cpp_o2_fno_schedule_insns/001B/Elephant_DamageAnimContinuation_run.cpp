/* matching device: -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"

struct X { u8 pad[0x148]; s32 h148; f32 f14C; s32 h150; f32 f154; f32 f158; u8 pad2[0x14]; s32 h170; };
struct S { u8 pad[0x38]; X *x; u8 pad2[0x624]; u8 a660[4]; };
extern "C" int hit_level_Machine_dispatch(void *, s32);
extern "C" int zak_zou_Machine_dispatch(S *, s32);

template <class T> static inline void Set(T &d, T v) { d = v; }

/* When the damage motion ends, resets the model settings and requests recovery followed by a trample. */
extern "C" void Elephant_DamageAnimContinuation_run(void *a, void *b, S *p)
{
    hit_level_Machine_dispatch(p->a660, 2);
    X *x = p->x;
    Set(x->h170, 1);
    Set(x->h148, -1);
    Set(x->f158, 0.0f);
    Set(x->h150, -1);
    Set(x->f154, 0.0f);
    Set(x->f14C, 0.0f);
    zak_zou_Machine_dispatch(p, 11);
}
