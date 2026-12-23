#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Vec4(x, y, z, w) (zw pair first, as func_0044BA18) */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

typedef float v4sf __attribute__((vector_size(16)));

void func_00108DE8(void *);
void func_0010CD14(void *);
u128 func_00108830(void);
void func_0010D080(void *, u128);

typedef struct {
    u8 pad[0x1B0];
    u8 timer[4];
    u8 active;
    u8 pad1B5[0x6BB];
    u8 effect[1];
} boss_Laser_006A48B8;

void boss_Laser_006A48B8_interact(boss_Laser_006A48B8 *self)
{
    func_00108DE8(self->timer);
    if (self->active) {
        v4sf p;
        func_0010CD14(self->effect);
        p = (v4sf)func_00108830();
        p = __builtin_mips5900_vadd(15, p, (v4sf)MakeVec4(0.0f, 5.0f, 0.0f, 0.0f), p);
        func_0010D080(self->effect, (u128)p);
    }
}
