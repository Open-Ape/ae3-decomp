/* Creates the model of a pickup for its kind and starts the model's update effect. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };

struct Rows {
    Pair x, y, z;
    Vec position;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; position = m.position; }
};

struct Model { u8 pad00[0x20]; u64 flags; };
struct Sound { u8 pad00[0x38]; Model *model; };

/* Layout inferred from the update and drawing functions. */
struct Pickup {
    u8 pad00[0x24];
    void *owner;
    u8 pad28[0x34 - 0x28];
    Model *model;
    u8 pad38[0x50 - 0x38];
    Sound sound;
    u8 pad8C[0xA0 - 0x8C];
    Vec position;
    u8 padB0[0x164 - 0xB0];
    f32 shade;
};

/* Model name of each kind, or null when the kind has no model. */
struct ModelNames { const char *text[12]; };

extern "C" {
extern s32 D_00649910; /* nonzero selects the girl's extra life */
extern const ModelNames D_006DEA70;
extern const char D_006DEAA0[]; /* itm_1up_girl */
void func_002465D0(Sound *);
void func_00267DC0(Model *, s32, f32, f32);
Model *func_0027F8CC(void *, const Name &, const Rows &, s32);
Name Octaword_fromText(const char *);
void func_00441F40(Rows *);
void func_004D3474(Pickup *self, u32 kind);
}

static inline Name toName(const char *text) { return Octaword_fromText(text); }

/* matching device: the scratch matrix is a default argument, so its stack slot stays reserved
 * until the caller's expression ends. */
static inline Rows translation(Vec position, Rows m = Rows())
{
    func_00441F40(&m);
    /* w starts unset; the two moves together write every lane. */
    Vec w;
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair none = (Pair)(s128)0;
    Pair last = __builtin_mips5900_pcpyud(none, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair y = __builtin_mips5900_pcpyud(last, none);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.position = w;
    m.x = (Pair)x;
    m.y = y;
    m.z = (Pair)z;
    return Rows(m);
}

void func_004D3474(Pickup *self, u32 kind)
{
    ModelNames names = D_006DEA70;
    const char *name = names.text[kind];
    if (kind == 9 && D_00649910)
        name = D_006DEAA0;
    if (names.text[kind]) {
        self->shade = 1.0f;
        self->model = func_0027F8CC(self->owner, toName(name), translation(self->position), 0);
        self->model->flags = 0x100;
        func_00267DC0(self->model, 0, 0.0f, 1000.0f);
    } else {
        self->model = 0;
    }
    self->sound.model = self->model;
    func_002465D0(&self->sound);
}
