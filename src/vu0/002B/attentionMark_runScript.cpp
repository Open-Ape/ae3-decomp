/* matching device: -mvu0-use-vf1-vf31 enables the matrix product. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from this script and from the packet writer attentionMark_draw. */
struct Sprite {
    Vec position;
    f32 u0, v0, u1, v1;
    f32 width, height;
    u8 pad28[14];
    s16 alpha;
};

struct Particle {
    u8 pad0[0x20];
    Vec matrix[4];
    s16 wait;
    u8 pad62[14];
    Sprite sprite;
    const s32 *script;
};

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline Vec transform(const Particle *self, Vec point)
{
    Vec sum, result;
    sum = __builtin_mips5900_vmulbc(15, self->matrix[0], point, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, self->matrix[1], point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, self->matrix[2], point, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, self->matrix[3], point, 8, result);
}

/* Runs the particle's script up to the next wait. Returns -1 when the script ends. */
extern "C" s32 attentionMark_runScript(Particle *self)
{
    const s32 *script = self->script;
    s32 running = 1;
    Sprite *sprite = &self->sprite;
    do {
        const s32 *arg = script + 1;
        switch (*script) {
        case 'P':
        case 'p': {
            script = arg + 3;
            /* matching device: the coordinates are converted from last to first. */
            f32 z = arg[2] * 0.01f;
            f32 y = arg[1] * 0.01f;
            f32 x = arg[0] * 0.01f;
            sprite->position = transform(self, pack(x, y, z, 1.0f));
            break;
        }
        case 'A':
        case 'a':
            /* One of four 32-pixel frames in a 128-pixel texture. */
            script = arg + 1;
            sprite->v0 = 1.0f / 128.0f;
            sprite->v1 = 67.0f / 128.0f;
            sprite->u0 = (arg[0] * 32 + 0.5f) * (1.0f / 128.0f);
            sprite->u1 = sprite->u0 + 31.0f / 128.0f;
            break;
        case 'E':
        case 'e':
            return -1;
        case 'T':
        case 't':
            script = arg + 1;
            sprite->alpha += arg[0] / 2;
            break;
        case 'W':
        case 'w':
            script = arg + 1;
            self->wait = arg[0];
            running = 0;
            break;
        case 'Z':
        case 'z': {
            script = arg + 2;
            /* matching device: the height is read before the width is updated. */
            f32 height = arg[1];
            sprite->width += arg[0] * 0.01f;
            sprite->height += height * 0.01f;
            break;
        }
        default:
            return 0;
        }
    } while (running);
    self->script = script;
    return 0;
}
