/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Name {
    u128 lo, hi;
};

/* The creation parameters: 0x90 bytes, with the clip name at 0x20. */
struct Settings {
    u8 pad0[0x20];
    Name clip; /* 0x20 */
    u8 pad40[0x50];
};

struct Rows {
    u128 x, y, z, w;
};

extern "C" {
extern const char D_006B6C90[]; /* the object's virtual table */
extern const char D_006B6CC8[]; /* the callback's virtual table */
void func_0020AE70(void *, const char *, s32, const Settings *, s32);
void *func_0025F0CC(void);
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(void *, s32);
void func_0037A6DC(void *, f32);
void func_0037D5C0(void *);
void func_00441F40(void *);
}
void *operator new(__SIZE_TYPE__) throw();

struct Timer {
    f32 value;
    Timer(f32 v) { func_0037A6DC(this, v); }
};

struct Clip {
    s32 handle;
};

struct Object {
    const char *vt;      /* 0x000 */
    u8 pad4[0x5C];
    Settings settings;   /* 0x060 */
    f32 timer;           /* 0x0F0 */
    s32 phase;           /* 0x0F4 */
    u8 active;           /* 0x0F8 */
    s32 target;          /* 0x0FC */
    u8 list[8];          /* 0x100 */
    Clip *clip;          /* 0x108 */
    Rows matrix;         /* 0x110 */
    const char *notifyVt; /* 0x150 */
    Object *notifyOwner; /* 0x154 */
};

static inline Rows Identity()
{
    Rows m;
    func_00441F40(&m);
    v2di zero = (v2di)(__int128_t)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud((v2di)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return m;
}

/* The constructor of the object named "RAfterCam": default state, a timer of 100 and its named clip. */
extern "C" void func_0060F51C(Object *self, const Settings *settings)
{
    func_0020AE70(self, "RAfterCam", 0x160, settings, 5);
    self->vt = D_006B6C90;
    self->settings = *settings;
    func_0037A6DC(&self->timer, 0.0f);
    self->phase = 0;
    self->active = 0;
    self->target = 0;
    func_0037D5C0(self->list);
    self->clip = 0;
    self->matrix = Identity();
    self->notifyVt = D_006B6CC8;
    self->notifyOwner = self;
    self->timer = Timer(100.0f).value;
    s32 handle = func_0025F14C(func_0025F0CC(), &self->settings.clip);
    Clip *clip = (Clip *)operator new(sizeof(Clip));
    func_0025F5DC(clip, handle);
    self->clip = clip;
}
