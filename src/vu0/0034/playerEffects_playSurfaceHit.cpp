#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Data {
    u8 pad[0x80];
    Name name;
    s128 key;
};

}

extern "C" {
extern u32 gameRandom;
extern const char D_00711EC0[];
extern const s128 D_00711EB0;
f32 Random_float(void *, f32, f32);
void *effects_playAlong(void *, s128 *, s128, s128, s128);
void *EffectHandle_playback(u16 *);
void surface_playSound(s128, void *, s32, const char *);

/* Can play the surface's impact effect, its shock sound or both when a gadget strikes a wall or the ground. */
void playerEffects_playSurfaceHit(s128 pos, s128 dir, Data *data, u8 spawn, u8 play)
{
    if (!data)
        return;
    if (spawn) {
        u32 addr = (u32)data + 0x80;
        if (addr && *(s8 *)&data->name) {
            Handle handle;
            Name name;
            f32 s = Random_float(&gameRandom, 0.48f, 0.6f);
            name = data->name;
            Vec up = (Vec)m2c_ee_vec4_bits(0, 2.0f, 0, 0);
            Vec point = __builtin_mips5900_vadd(15, (Vec)pos, up, up);
            s128 size = m2c_ee_vec4_bits(s, s, s, 0);
            effects_playAlong(&handle, &name.lo, (s128)point, size, dir);
            ((u8 *)EffectHandle_playback(&handle.id))[1] = 1;
        }
    }
    if (play && differentName(data->key, D_00711EB0))
        surface_playSound(pos, data, 0, D_00711EC0);
}
}
