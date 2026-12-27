/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the VU constant for both default vectors. */
register v4sf zero asm("vf0");
void *_Znwj(u32);
extern char OrderPathReplay_vtable[];

/* Makes the order "path_replay" for a level script from five values, among them place on the path, speed and stop
 * condition; the order does nothing with them. */
void *OrderPathReplay_create(void *src)
{
    void *p = _Znwj(0x90);
    /* matching device: Keep the source address live across allocation. */
    __asm__("" : "+r"(src));
    M2C_FIELD(p, void **, 0) = OrderPathReplay_vtable;
    M2C_FIELD(p, s32 *, 0x74) = M2C_FIELD(src, s32 *, 0);
    /* matching device: Schedule the first default vector before the scalar copy. */
    __asm__("sqc2 $vf0,%0" : "=m"(M2C_FIELD(p, v4sf *, 0x10)));
    M2C_FIELD(p, v4sf *, 0x20) = zero;
    M2C_FIELD(p, s32 *, 0x30) = 0;
    M2C_FIELD(p, s32 *, 0x40) = 0;
    M2C_FIELD(p, s32 *, 0x78) = M2C_FIELD(src, s32 *, 0x4);
    M2C_FIELD(p, s32 *, 0x7C) = M2C_FIELD(src, s32 *, 0x8);
    M2C_FIELD(p, s32 *, 0x80) = M2C_FIELD(src, s32 *, 0xC);
    M2C_FIELD(p, s32 *, 0x84) = M2C_FIELD(src, s32 *, 0x10);
    return p;
}
