#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name;
extern "C" void func_0035AB88(Name *, const char *);
/* A 32-byte effect name. */
struct Name {
    s128 key[2];
    Name(const char *text) { func_0035AB88(this, text); }
};
/* Layout inferred from the field access. */
struct Stone { u8 pad[0x30]; s128 position; };

static inline s128 up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return (s128)v;
}

extern "C" {
extern s32 D_00697CF0;
/* matching device: the name is passed by reference and the result is unused. */
void func_00239324(const Name &, const char *, s128, s128, s32);
void func_0020C0F8(f32, f32, f32, f32);

/* The world is read before the position. */
static inline void playEffect(const char *name, s32 world, s128 position, s128 normal)
{
    func_00239324(Name(name), name, position, normal, world);
}

/* Plays the explosion of a sling stone where it landed and shakes the camera. */
void func_00339608(Stone *self)
{
    playEffect("sling_explosion", D_00697CF0, self->position, up());
    func_0020C0F8(0.3f, 2.0f, 0.5f, 0.0f);
}
}
