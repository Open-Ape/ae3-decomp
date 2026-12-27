/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name;
extern "C" void Octaword_fromText(Name *, const char *);
struct Name {
    Words v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
    Name(const char *text) { Octaword_fromText(this, text); }
};
struct Matrix { u128 x, y, z, pos; };
struct Handle { s32 value[4]; };
/* matching device: one local holds the handle and the name, which fixes their places in the frame. */
struct Burst {
    Handle handle;
    Name name;
    Burst(const Name &n) : name(n) {}
};

/* Layouts inferred from the effect names, the drop position and the final notification. */
struct Holder { virtual void slot0(); virtual void release(); };
struct Motion { u8 pad[0x254]; s32 sound; };
struct Entry { u8 pad[8]; const char *name; };
struct Self {
    u8 pad[4];
    s32 parent;
    u8 pad8[8];
    Holder *holder;
    u8 pad14[8];
    Motion *motion;
    void *model;
    u8 pad24[0x7A8 - 0x24];
    s32 mode;
    u8 pad7AC[0x15];
    bool shown;
    u8 pad7C2[0xD98 - 0x7C2];
    Entry *entry;
};

extern "C" {
extern const char D_006D1180[]; /* "btk_bak" */
extern const Name D_006D1160, D_007327B0;
void Matrix_construct(Matrix *);
const Name *enemy_getCenterMarkName();
s32 Puppet_getMarkMatrixByName(void *, const Name *, Matrix *);
void Exploade_create(const Name &, const char *, Vec, u128, s32);
void butanko_playSound(const Name &, u128, f32);
void cameras_shake(f32, f32, f32, f32);
/* matching device: the definition returns a pointer, which is not used here. */
void effects_playWithMatrix(Handle *, const Name &, const Matrix *);
/* matching device: the last argument is a pointer in the definition; this call passes 0. */
void dropItems(Vec *, s32, s32, s32);
void Puppet_show(void *, s32);
/* matching device: the definition returns the same address as s32. */
void *getAreaValues();
void Variables_setNumber(void *, void *, s32);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec upward()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

/* Plays the effect for the current mode, then hides the object and tells its holder. */
extern "C" void enemy_Butanko_finishDestruction(Self *self)
{
    Matrix m;
    Matrix_construct(&m);
    Puppet_getMarkMatrixByName(self->model, enemy_getCenterMarkName(), &m);
    if (self->mode == 2) {
        Vec up = upward();
        Exploade_create(Name(D_006D1160), D_006D1180, (Vec)m.pos, (u128)up, self->parent);
        u128 at = m.pos;
        butanko_playSound(Name(self->entry->name), at, 1.0f);
        cameras_shake(0.5f, 7.0f, 1.0f, 0.0f);
    } else {
        Burst burst(D_007327B0);
        effects_playWithMatrix(&burst.handle, burst.name, &m);
        u128 at = m.pos;
        butanko_playSound(Name(self->entry->name), at, 1.0f);
    }
    Vec place = add((Vec)m.pos, (Vec)pack(0.0f, 10.0f, 0.0f, 1.0f));
    dropItems(&place, 0, self->motion->sound, 0);
    Puppet_show(self->model, 0);
    Variables_setNumber(getAreaValues(), (void *)(self->parent + 0x10), 1);
    if (self->holder)
        self->holder->release();
    self->shown = false;
}
