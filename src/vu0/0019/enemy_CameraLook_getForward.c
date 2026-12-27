#include "common.h"

typedef float v4sf_19D594 __attribute__((vector_size(16)));

typedef struct {
    u8 pad[0x90];
    v4sf_19D594 r[4];
} S_19D594;

/* Returns the cached aiming mark's forward direction for the sight check during Follow. */
v4sf_19D594 enemy_CameraLook_getForward(S_19D594 *p) {
    register v4sf_19D594 vf0 asm("vf0");
    v4sf_19D594 v, t, o;
    v = __builtin_mips5900_vsub(11, vf0, vf0, v);
    v = __builtin_mips5900_vaddbc(4, vf0, vf0, 8, v);
    t = __builtin_mips5900_vmulbc(15, p->r[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, p->r[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, p->r[2], v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, p->r[3], v, 8, o);
    return o;
}
