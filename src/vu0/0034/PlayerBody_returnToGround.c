/* matching device: enable VU0 for the two vertical offsets. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the zero and one lanes. */
register Vec unit asm("vf0");

typedef struct {
    u8 pad[0x10];
    f32 x, y;
    u8 pad18[8];
    s128 pos[3];
    u8 pad50[12];
    f32 height;
    u8 pad60[0x1A0];
    f32 a, b;
    u8 pad208[8];
    s128 velocity[3];
    u8 pad240[0xD0];
    s128 ground;
} State;

typedef struct { s128 pos; u8 pad[0x1C]; u8 hit; u8 tail[3]; } Hit;
void LineHit_construct(Hit *, s128, s128, s32, s32, s32);
void PlayerBody_startPush(State *, s128, s32, f32, f32);

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace Y while keeping the other lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

void PlayerBody_returnToGround(State *s, u8 check, f32 distance)
{
    Hit hit;
    s32 reset = 1;
    f32 down = -distance;
    if (check) {
        /* matching device: write XZW and then Y before either vector is used. */
        Vec a, b;
        asm("" : "=j"(a), "=j"(b));
        /* matching device: put the position in t7 for the height insertion. */
        register s128 base asm("t7") = s->pos[0];
        Vec pos = (Vec)SetY(base, s->height);
        a = __builtin_mips5900_vsub(13, unit, unit, a);
        b = __builtin_mips5900_vsub(13, unit, unit, b);
        a = __builtin_mips5900_vaddbc(2, unit, unit, 8, a);
        b = __builtin_mips5900_vaddbc(2, unit, unit, 8, b);
        a = __builtin_mips5900_vmulf(15, a, 5.0f, a);
        b = __builtin_mips5900_vmulf(15, b, down, b);
        Vec start = __builtin_mips5900_vadd(15, pos, a, a);
        Vec end = __builtin_mips5900_vadd(15, pos, b, b);
        LineHit_construct(&hit, (s128)start, (s128)end, 0, 0, 0);
        if (hit.hit) {
            reset = 0;
            s128 zw = m2c_ee_ppacw_bits(1.0f, hit.pos);
            s->ground = m2c_ee_pcpyld(m2c_ee_prot3w(zw), hit.pos);
        }
    }
    if (reset) {
        s->velocity[1] = s->velocity[2] = s->velocity[0] = 0;
        s128 p = SetY(s->ground, 0.0f);
        s->x = s->y = 0.0f;
        s->pos[1] = s->pos[2] = s->pos[0] = p;
        s->a = s->b = 0.0f;
        PlayerBody_startPush(s, (s128)0, 0, 0.0f, 0.0f);
    }
}
