/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name;
extern "C" void func_0035AB88(Name *, const char *) throw();
struct Name {
    u128 lo, hi;
    Name() {}
    Name(const char *text) { func_0035AB88(this, text); }
};
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");
struct Settings { Name first, second, third, kind; };
struct Params { Name model, clip; u128 spare; Entry entry; u8 tail[16]; };
struct Child;
/* matching device: caller types; the matched definition is "void func_0037F5DC(Self *self, Params *p)". */
extern "C" void func_0037F5DC(Child *, const Params &) throw();
struct Child {
    u8 data[0xE0];
    Child(const Params &params) { func_0037F5DC(this, params); }
};
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    Child **begin, **end, **limit, *child;
    Entry entry;
    s32 first, second;
    bool active;
    u128 data[0x29];
    const char *vt2;
    u128 sub[8];
    void *handle;
    Vec origin, pos;
    f32 angle, time;
    Vec dir;
    s32 a, b, c, d;
    f32 phase, scale;
    s32 e, f;
    Vec offset;
    bool visible, done;
    s32 frame, start, stop;
    f32 range;
    s32 count;
    bool ready;
    s32 index, mode, state;
    u128 initial;
};
extern "C" {
extern const char D_0071A330[], D_006B5CF0[], D_006B5D28[], D_0071A340[], D_0071A350[],
                  D_0071A360[], D_0071A370[], D_0071A380[], D_0071A398[], D_0071A3B0[],
                  D_0071A3C8[], D_0071A3E8[], D_0071A3F8[], D_0071A408[];
extern Name D_007451E0, D_007451C0, D_00745180, D_007451A0;
extern u8 D_00698E48[];
extern void *D_00699A00;
extern s32 D_006999C8, D_006999CC, D_006999D0;
extern f32 D_006999E4, D_006999E8, D_006999D4, D_006999D8, D_006999DC;
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
Entry func_00379B9C(const Name &, s32);
void func_004432CC(void *);
void func_004E16F4(void *);
/* matching device: caller types; the matched definition is "s128 *func_002A1AE0(s32 arg0)". */
void *func_002A1AE0(const Settings *);
f32 func_0036F548(void *, f32, f32);
/* matching device: caller types; the matched definition is "s32 func_00384444(s32 arg0, s32 arg1)". */
s32 func_00384444(void *, const char *);
/* matching device: caller types; the matched definition is "f32 func_003843F8(s32 arg0, M2C_UNK *arg1)". */
f32 func_003843F8(void *, const char *);
void func_0037E7A8(Params *, Self *);
/* matching device: caller types; the matched definition is "void func_0037F5DC(Self *self, Params *p)". */
void func_0037F5DC(Child *, const Params &) throw();
/* matching device: caller types; the matched definition is "void func_005DEFEC(vector *v, const _Tp &__x)". */
void func_005DEFEC(void *, Child **);
/* matching device: caller types; the matched definition is "void func_0037F180(Owner *self, const Name *name, f32 scale)". */
void func_0037F180(void *, const Name &, f32);
/* matching device: caller types; the matched definition is "void func_0037F360(void **arg0, void *arg1)". */
void func_0037F360(void *, const Name &);
/* matching device: caller types; the matched definition is "M2C_UNK *func_002716BC(void)". */
void *func_002716BC();
/* matching device: caller types; the matched definition is "s32 func_003713F8(void *table, const QuadwordPair *key)". */
s32 func_003713F8(void *, Settings *);
}

static inline s32 equalWords(u128 a, u128 b)
{
    u64 inverse = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverse));
    return result;
}

/* matching device: every comparison is expanded in place. */
static inline s32 isKind(Self *self, const char *text) __attribute__((always_inline));
static inline s32 isKind(Self *self, const char *text)
{
    Name name(text);
    s32 equal = 0;
    if (equalWords(self->settings.kind.lo, name.lo))
        equal = equalWords(self->settings.kind.hi, name.hi) != 0;
    return equal;
}

/* The original reads the result before it is set when the settings name neither of the two sorts. */
static inline s32 kind(Self *self)
{
    s32 result;
    if (isKind(self, D_0071A3E8))
        result = 1;
    else if (isKind(self, D_0071A3F8))
        result = 0;
    return result;
}

extern "C" void func_005EF340(Self *self, const Settings *settings)
{
    /* matching device: unused quadword that keeps the parameters at their stack position. */
    u128 spare[1];
    Params params;
    func_0020AE70(self, D_0071A330, 0x550, settings, 5);
    self->vt = D_006B5CF0;
    self->settings = *settings;
    self->begin = 0;
    self->end = 0;
    self->limit = 0;
    func_00379864(&self->entry);
    self->second = self->first = 1;
    self->active = false;
    func_004432CC(self->data);
    self->vt2 = D_006B5D28;
    func_004E16F4(self->sub);
    self->handle = func_002A1AE0(settings);
    self->origin = basis;
    self->pos = basis;
    self->angle = 0;
    self->time = 0;
    self->c = 0;
    self->d = 0;
    self->scale = 1;
    self->e = 0;
    self->f = 0;
    self->offset = basis;
    self->visible = false;
    self->done = false;
    self->frame = 0;
    self->start = 0;
    self->stop = 0;
    self->count = 0;
    self->ready = false;
    self->index = 0;
    self->mode = 0;
    self->state = 0;
    self->dir = basis;
    self->a = 0;
    self->b = 0;
    self->phase = func_0036F548(D_00698E48, self->angle, 6.283185482f);
    self->range = 100;
    D_006999C8 = func_00384444(D_00699A00, D_0071A340);
    D_006999CC = func_00384444(D_00699A00, D_0071A350);
    D_006999D0 = func_00384444(D_00699A00, D_0071A360);
    D_006999E4 = func_003843F8(D_00699A00, D_0071A370);
    D_006999E8 = func_003843F8(D_00699A00, D_0071A380);
    D_006999D4 = func_003843F8(D_00699A00, D_0071A398);
    D_006999D8 = func_003843F8(D_00699A00, D_0071A3B0);
    D_006999DC = func_003843F8(D_00699A00, D_0071A3C8);
    func_0037E7A8(&params, self);
    self->initial = params.entry.pos = func_00379B9C(Name(self->settings.second), 1).pos;
    if (kind(self) == 0) {
        params.model = D_007451E0;
        params.clip = D_007451C0;
    } else if (kind(self) == 1) {
        params.model = D_00745180;
        params.clip = D_007451A0;
    }
    Child **slot = &self->child;
    self->child = new Child(params);
    func_005DEFEC(&self->begin, slot);
    func_0037F180(self->child, Name(params.clip), 3.5f);
    func_0037F360(self->child, Name(D_0071A408));
    if (kind(self) == 1 && (u8)func_003713F8(func_002716BC(), &self->settings))
        self->visible = true;
}
