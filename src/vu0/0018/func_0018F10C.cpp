/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name;
extern "C" void func_0035AB88(Name *, const char *);
struct Name {
    Words v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
    Name(const char *text) { func_0035AB88(this, text); }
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
void func_00441F40(Matrix *);
const Name *func_004A06CC();
/* matching device: the definition returns a pointer, which is not used here. */
void func_00277D0C(void *, const Name *, Matrix *);
void func_00239324(const Name &, const char *, Vec, u128, s32);
void func_0018C3B8(const Name &, u128, f32);
void func_0020C0F8(f32, f32, f32, f32);
/* matching device: the definition returns a pointer, which is not used here. */
void func_0016563C(Handle *, const Name &, const Matrix *);
/* matching device: the last argument is a pointer in the definition; this call passes 0. */
void func_0020A7C8(Vec *, s32, s32, s32);
void func_0027651C(void *, s32);
/* matching device: the definition returns the same address as s32. */
void *func_00271764();
void func_00371424(void *, void *, s32);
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
extern "C" void func_0018F10C(Self *self)
{
    Matrix m;
    func_00441F40(&m);
    func_00277D0C(self->model, func_004A06CC(), &m);
    if (self->mode == 2) {
        Vec up = upward();
        func_00239324(Name(D_006D1160), D_006D1180, (Vec)m.pos, (u128)up, self->parent);
        u128 at = m.pos;
        func_0018C3B8(Name(self->entry->name), at, 1.0f);
        func_0020C0F8(0.5f, 7.0f, 1.0f, 0.0f);
    } else {
        Burst burst(D_007327B0);
        func_0016563C(&burst.handle, burst.name, &m);
        u128 at = m.pos;
        func_0018C3B8(Name(self->entry->name), at, 1.0f);
    }
    Vec place = add((Vec)m.pos, (Vec)pack(0.0f, 10.0f, 0.0f, 1.0f));
    func_0020A7C8(&place, 0, self->motion->sound, 0);
    func_0027651C(self->model, 0);
    func_00371424(func_00271764(), (void *)(self->parent + 0x10), 1);
    if (self->holder)
        self->holder->release();
    self->shown = false;
}
