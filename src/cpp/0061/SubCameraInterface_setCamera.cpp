#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: v with its w lane set to 1.0f (the game's ppacw/prot3w/pcpyld helper, as in PlayerDebugCapsule_draw) */
static inline v4si SetW1(v4si v)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

struct Seg {
    u8 pad0[0x30];
    v4si from;
    v4si to;
    v4si color;
};
struct Owner {
    u8 pad0[0x58];
    Seg *seg;
    u8 pad5C[0x38];
    s32 a;
    s32 b;
};
struct Obj {
    u8 pad0[4];
    Owner *owner;
};

extern "C" {
void SceneCamera_setWide(void *, s32);
void SceneCamera_setSize(void *, s32, s32);
void SceneCamera_lookAt(void *, v4si, v4si, v4si, f32);
void SceneCamera_update(void *);
}

/* Sets the camera of the scene for the second picture: size of the texture, position, target and up direction. */
extern "C" s32 SubCameraInterface_setCamera(Obj *p, void *ctx)
{
    Seg *s = p->owner->seg;
    SceneCamera_setWide(ctx, 0);
    SceneCamera_setSize(ctx, p->owner->a, p->owner->b);
    v4si from = s->from;
    v4si to = s->to;
    SceneCamera_lookAt(ctx, SetW1(from), SetW1(to), s->color, 0.0f);
    SceneCamera_update(ctx);
    return 1;
}
