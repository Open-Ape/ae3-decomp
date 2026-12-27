/* Updates one marker for a frame: its turn, its sway and whether it is shown. Returns the next marker. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: VU0 constant register */
register Vec unit asm("vf0");

struct Name { s128 q[2]; };

struct Model {
    u8 pad[0x30];
    u8 visible;
};

struct Node {
    union { Vec position; s128 positionBits; };
    Vec offset;     /* 10 */
    Node *next;     /* 20 */
    Model *model;   /* 24 */
    s32 id;         /* 28 */
    s32 timer;      /* 2C */
    f32 angle;      /* 30 */
    s32 flags;      /* 34 */
};

extern "C" {
extern const char D_006FA890[];
extern u8 gameRandom[];
s32 mgsPlayer_needsItem(s32) throw();
Name Octaword_fromText(const char *) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32) throw();
f32 Random_float(void *, f32, f32) throw();
f32 Vector_dot(Vec, Vec) throw();
Node *MGSItem_update(Node *self, s128 viewer);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    /* matching device: the result is written over the squared length, which keeps both in one register. */
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec unitY()
{
    /* The subtract sets XZW. The add then sets Y. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

/* matching device: ppacw takes the float bits, X and Y first. */
static inline Vec vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

Node *MGSItem_update(Node *self, s128 viewer)
{
    if (self->flags & 0x8000) {
        if (mgsPlayer_needsItem(self->id)) {
            self->model->visible = 1;
            self->flags &= ~0x8000;
            sound_playAt(Octaword_fromText(D_006FA890), self->positionBits, 64, 64, 0, 0, 0, 1.0f);
        }
    } else {
        self->angle += 0.052359876f;
        if (self->angle > 3.1415927f)
            self->angle -= 6.2831855f;
        if (--self->timer >= 0) {
            f32 t = self->timer * (1.0f / 60.0f);
            Vec sway = scale(scale(normalized(vector(Random_float(gameRandom, -1.0f, 1.0f), 1e-8f,
                                                     Random_float(gameRandom, -1.0f, 1.0f), 0.0f)), 1.5f), t);
            self->offset = add(sway, scale(unitY(), 2.0f));
        }
        Vec d = sub((Vec)viewer, self->position);
        if (Vector_dot(d, d) < 6.6f * 6.6f)
            self->model->visible = 0;
        else
            self->model->visible = 1;
    }
    return self->next;
}
