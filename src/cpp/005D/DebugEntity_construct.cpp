#include "game/entity/DebugEntity.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si q[2];
    Name() { q[0] = (v4si)(__int128_t)0; q[1] = (v4si)(__int128_t)0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

static inline bool isModel(DebugEntitySettings *p, const Name &k)
{
    return Eq128(k.q[0], (const v4si &)p->model.lo) && Eq128(k.q[1], (const v4si &)p->model.hi);
}
static inline bool isAnimation(DebugEntitySettings *p, const Name &k)
{
    return Eq128((const v4si &)p->animation.lo, k.q[0]) && Eq128((const v4si &)p->animation.hi, k.q[1]);
}
static inline bool isType(DebugEntity *self, const Name &k)
{
    return Eq128((const v4si &)self->settings.type.lo, k.q[0]) && Eq128((const v4si &)self->settings.type.hi, k.q[1]);
}
static inline bool isName(DebugEntity *self, const Name &k)
{
    return Eq128((const v4si &)self->settings.name.lo, k.q[0]) && Eq128((const v4si &)self->settings.name.hi, k.q[1]);
}

struct Blk { v4si a, b; };
inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Sub110 { u8 pad[0x70]; };

struct Model { u8 pad[0xFC]; s32 fFC; };
struct Res { u8 pad[0x14]; s32 f14; };

extern "C" {
extern char D_00717C40[];
extern char D_00717C48[];
extern char D_00717C50[];
extern char D_00717C60[];
extern char D_00717C70[];
extern char D_00717C78[];
extern char D_00717C88[];
extern char D_00717CA8[];
extern char D_00717CB0[];
extern char D_00717CB8[];
extern char D_00717CD0[];
extern char D_00717CD8[];
extern char D_00717CE8[];
extern char D_00717CF8[];
extern char D_00717D10[];
extern char D_00717D20[];
extern char D_00717D30[];
extern char D_00717D38[];
extern char D_00717D48[];
extern char D_00717D60[];
extern Name D_00717C20;
extern void *DebugEntity_vtable[];
extern void *D_006B4C80[];

void Entity_construct_base(void *, const char *, u32, void *, s32);
void func_00379B9C(Sub110 *, Name, s32) throw();
void ***func_00281870(void) throw();
s32 func_0028197C(void ***, const Name &) throw();
s32 func_0037A1CC(Sub110 *) throw();
Model *func_0027FD74(s32, Name *, const Name &, s32, s32) throw();
Model *func_0027F8CC(s32, Name *, s32, s32) throw();
void func_0023C3D8(s32, Name *) throw();
void **func_0023F4A0(void) throw();
void func_0023F6C4(void **, Name *, Model *) throw();
void **func_002410F8(void) throw();
void func_00241200(s32 *, Name *, Model *) throw();
void **func_00252E1C(void) throw();
s32 func_00252C18(char *) throw();
s32 func_00252C70(s32 *, const char *, s32, s32, s32, s32) throw();
void func_00252CF0(void **, s32) throw();
u8 *func_00252D10(s32 *, s32) throw();
void func_00252D28(s32 *, s32, s32, s32, s32) throw();
void func_00268B34(Model *, const Name &) throw();
s32 *func_0026A854(void *) throw();
void func_0026A980(void *, const Name &, const Name &, s32) throw();
Name Octaword_fromText(const char *s) throw();
void DebugEntity_construct(DebugEntity *self, DebugEntitySettings *p);
}


static inline void Check3(const Name &, const Name &, const Name &) {}

void DebugEntity_construct(DebugEntity *self, DebugEntitySettings *p)
{
    Entity_construct_base(self, D_00717C40, 0x1A0, p, 5);
    *(void **)self = DebugEntity_vtable;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.time = 0;
    self->trigger.next = 0;
    self->trigger.vtable = D_006B4C80;
    self->settings = *p;
    {
        // Retail leaves a 32-byte slot unwritten before the by-value copy.
        Blk unused;
        func_00379B9C((Sub110 *)&self->transform, *(Name *)&p->place, 1);
    }
    self->touched = 0;
    self->hit = 0;
    self->plays = 0;
    self->f187 = 0;
    self->angle = 0;
    {
        Name *model = (Name *)&p->model;
        s32 h = func_0028197C(func_00281870(), Octaword_fromText(D_00717C48));
        if (isModel(p, Octaword_fromText(D_00717C50))) {
            s32 x = func_0037A1CC((Sub110 *)&self->transform);
            self->model = func_0027FD74(h, model, Octaword_fromText(D_00717C60), x, 0);
        } else {
            self->model = func_0027F8CC(h, model, func_0037A1CC((Sub110 *)&self->transform), 0);
        }
    }
    if (!isAnimation(p, Name())) {
        func_0023C3D8(((Model *)self->model)->fFC, (Name *)&p->animation);
    }
    func_0023F6C4(func_0023F4A0(), (Name *)&p->model, (Model *)self->model);
    func_00241200((s32 *)func_002410F8(), (Name *)&p->model, (Model *)self->model);
    Octaword_fromText(D_00717C70);
    if (isType(self, Octaword_fromText(D_00717C78))) {
        void **m = func_00252E1C();
        self->texture = func_00252C70((s32 *)m, D_00717C88, func_00252C18((char *)func_00252E1C()), 0x40, -1, -1);
        func_00252CF0(m, 1);
        func_00252D28((s32 *)m, self->texture, ((Res *)func_00252D10((s32 *)m, self->texture))->f14, 2, 0);
        self->f190 = -1;
        self->f194 = -1;
        self->f198 = 0;
        Check3(Octaword_fromText(D_00717CA8), Octaword_fromText(D_00717CB0), Octaword_fromText(D_00717CB8));
    }
    {
        Name d = D_00717C20;
        // Retail constructs the new name in the slot holding the copied global.
        new (&d) Name(Octaword_fromText(D_00717CD0));
        if (isType(self, d)) {
            func_00268B34((Model *)self->model, Octaword_fromText(D_00717CD8));
            func_00268B34((Model *)self->model, Octaword_fromText(D_00717CE8));
            func_00268B34((Model *)self->model, Octaword_fromText(D_00717CF8));
            func_00268B34((Model *)self->model, Octaword_fromText(D_00717D10));
            func_00268B34((Model *)self->model, Octaword_fromText(D_00717D20));
            if (isName(self, Octaword_fromText(D_00717D30))) {
                func_0026A980(func_0026A854(self->model), Octaword_fromText(D_00717D38), Octaword_fromText(D_00717D48), 0);
            } else {
                func_0026A980(func_0026A854(self->model), Octaword_fromText(D_00717D38), Octaword_fromText(D_00717D60), 0);
            }
        }
    }
}
