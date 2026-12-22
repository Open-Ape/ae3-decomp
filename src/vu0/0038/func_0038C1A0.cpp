#include "common.h"

typedef long long v2di __attribute__((vector_size(16)));

struct Vec;

/* Reference to one word of a vector. */
struct __attribute__((aligned(16))) Lane {
    Vec *vec;
    s32 index;
    Lane(Vec *v, s32 i) : vec(v), index(i) {}
    operator f32() const;
    const Lane &operator=(f32 f) const;
    const Lane &operator=(const Lane &o) const { return *this = (f32)o; }
};

struct Vec {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

/* Inferred from the allocation, the initialization stores and the group calls. */
struct Group {
    struct Layout {
        u8 pad[8];
        f32 length;
    } *layout;
    void *tracks, *slots;
    s32 field0C, field10, field14, field18;
    Group()
    {
        layout = 0;
        slots = 0;
        tracks = 0;
        field0C = 0;
        field10 = 0;
        field14 = 0;
    }
};

struct GroupLoader {};

/* Layout inferred from the setup stores. */
struct Cursor {
    Group *group;
    u8 pad04[4];
    f32 f08, f0C, f10;
    u8 pad14[0xC];
    Vec v20, v30;
    f32 f40, f44, f48;
};

extern "C" {
extern GroupLoader *D_006A3320;
s32 func_0038FCC4(void *, const char *, const char *, const char *);
/* matching device: the loader result is passed on as a word. */
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
#ifdef VERSION_SCPS_15096
void func_0038C1A0(Cursor *, s32);
#else
void func_0038C1A0(Cursor *, s32, const char *, const char *);
#endif
}

static inline GroupLoader *reader()
{
    if (!D_006A3320)
        D_006A3320 = new GroupLoader;
    return D_006A3320;
}

inline Lane::operator f32() const { return func_0044BD5C(vec->q, index); }

inline const Lane &Lane::operator=(f32 f) const
{
    Vec *v = vec;
    v->q = func_0044BD80(v->q, index, f);
    return *this;
}

static inline u128 insertLane(u128 v, s32 i, f32 f)
{
    v2di bits, mask = (v2di)(u128)0xFFFFFFFF;
    s32 sh = 16 - i * 4;
    /* matching device: the float bits go straight into the masking operation. */
    __asm__("pand %0,%1,%2" : "=r"(bits) : "r"(f), "r"(mask));
    /* matching device: rotate the value and the mask into the lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

static inline f32 extractLane(u128 v, s32 i)
{
    u128 t;
    f32 f;
    /* matching device: select the word with the EE shift register. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

#ifdef VERSION_SCPS_15096
void func_0038C1A0(Cursor *c, s32 id)
#else
void func_0038C1A0(Cursor *c, s32 id, const char *dir, const char *name)
#endif
{
    c->group = new Group;
    Group *group = c->group;
#ifdef VERSION_SCPS_15096
    func_0038D2DC(group, func_0038FCC4(reader(), "ui_pointer", "/static", "ui_static"));
#else
    func_0038D2DC(group, func_0038FCC4(reader(), "ui_pointer", dir, name));
#endif
    func_0038D610(group, id);
    func_0038DA5C(c->group, 12);
    Lane x = c->v20[0], y = c->v20[1], z = c->v20[2];
    c->v20.q = insertLane(c->v20.q, 2, 0.0f);
    c->v20.q = func_0044BD80(c->v20.q, 1, extractLane(c->v20.q, 2));
    x = y;
    c->v30[0] = c->v30[1] = c->v30[2] = 0.0f;
    c->f10 = 0.0f;
    c->f48 = 0.0f;
    c->f44 = 0.0f;
    c->f40 = 0.0f;
    c->f08 = 0.0f;
    c->f0C = c->group->layout->length - 1.0f;
}
