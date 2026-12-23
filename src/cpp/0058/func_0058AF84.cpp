#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the constructors and the fade setters. A name fills two quadwords. */
struct Name { s128 lo, hi; };
struct Fade {
    const char *vtable;
    u8 pad04[0x68];
    void *owner;
    f32 time, duration;
    f32 (*curve)(f32);
    f32 value, from, to, clock;
    bool shown;
};
struct Panel {
    const char *vtable;
    u8 pad04[8];
    void **slots;
    u8 pad10[0x20];
    void *entry;
    Fade *fade;
    u8 pad38[8];
    const char *actionVtable;
    s32 f44, f48;
    const f32 *table;
    s32 f50, f54, f58;
    f32 delay;
    s32 f60;
    u8 pad64[0xC];
    s128 f70;
    bool open, busy;
};

/* matching device: preserve operand order in the scalar minimum. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

extern "C" {
extern const char D_006B2278[], D_006B3C88[], D_006B2178[];
extern const f32 D_00697148[];
f32 func_0057F64C(f32);
void func_0033C35C(Fade *, s32);
void func_003235D4(Panel *, void *, s32);
void func_0058DE60(void *);
Name func_00350D00(s32, const char *);
void *func_003244CC(Panel *, Name *);
void func_00344534(void *, s32);
void *_Znwj(u32);
void func_0058DECC(void *, void *);
s32 func_00350970();
Name Octaword_fromText(const char *);
void func_0033BE88(Fade *, Name *, Name *, s32);

static inline Fade *makeFade(Panel *panel, s32 shown)
{
    Fade *fade = (Fade *)_Znwj(0x90);
    Name none;
    none.lo = 0;
    none.hi = 0;
    Name spare; /* unused stack slot */
    Name name = Octaword_fromText("gm_g_knt_grd");
    /* matching device: set up the first argument ahead of the two names. */
    register Fade *target asm("a0") = fade;
    asm("" : "+r"(target));
    func_0033BE88(target, &name, &none, 0);
    fade->vtable = D_006B2178;
    fade->owner = panel;
    fade->time = 0;
    fade->shown = shown;
    fade->duration = 0;
    fade->curve = 0;
    fade->value = 0;
    fade->from = 0;
    fade->to = 0;
    return fade;
}
static inline void show(Fade *fade, bool on)
{
    func_0033C35C(fade, 1);
    f32 zero = 0.0f;
    f32 duration = 0.3f;
    fade->clock = zero;
    fade->time = zero;
    fade->from = fade->value;
    fade->duration = duration;
    fade->to = 1.0f;
    fade->time = least(zero, duration);
    fade->curve = func_0057F64C;
    fade->shown = on;
}

void func_0058AF84(Panel *self, void *owner)
{
    func_003235D4(self, owner, 1);
    self->vtable = D_006B2278;
    func_0058DE60(&self->entry);
    self->f44 = 0;
    self->f48 = 3;
    self->table = D_00697148;
    self->f50 = 0;
    self->f54 = 0;
    self->f58 = 0;
    self->delay = 0.3f;
    self->f60 = 0;
    self->f70 = 0;
    self->open = false;
    self->busy = false;
    self->actionVtable = D_006B3C88;
    Name name = func_00350D00(1, 0);
    Name copy = name;
    self->entry = func_003244CC(self, &copy);
    func_00344534(owner, 0);
    void **slots = self->slots;
    void *weapon = _Znwj(0x110);
    func_0058DECC(weapon, owner);
    *slots = weapon;
    s32 mode = func_00350970();
    if (mode == 1) {
        Fade *fade = makeFade(self, mode);
        self->fade = fade;
        if (!self->open) {
            self->open = mode;
            show(fade, mode);
        }
    }
}
}
