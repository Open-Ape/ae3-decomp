#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* Nonzero when both quadwords are equal. */
static inline s32 equal(u128 a, u128 b)
{
    v4si same = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    u128 wide = (u128)__builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)same);
    u64 low = wide;
    s32 result;
    /* matching device: nor and sltiu reduce the packed mask to 0 or 1. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(low));
    return result;
}

/* A name is two quadwords. */
struct Name { u128 a, b; };

extern "C" s128 D_0071DAB0;
struct Object {
    void *(**vt)(Object *, s128);
};
struct Player {
    void (**vt)(Player *, s32, s32);
};
static inline Player *player(Object *o) { return (Player *)o->vt[2](o, D_0071DAB0); }
struct Self {
    u8 pad[0xC];
    bool fC, fD, fE;
    u64 f10;
    u8 pad18[8];
    Name name;
    u8 handle[0x10];
};

extern "C" {
void func_0026ED90(Self *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
Object *getPlayer();
void func_0038872C(void *, const Name &);
Name Octaword_fromText(const char *);
void *func_002716BC();
s32 func_003713F8(void *, const Name &);
void func_003887E8(void *, const char *, const char *);
extern const char D_0071D5C8[], D_0071D5F0[], D_0071DDB0[], D_0071D288[], D_0071DDC0[];
}

static inline bool hasName(const Self *s)
{
    s32 none = equal(s->name.a, 0) && equal(s->name.b, 0);
    return none ^ 1;
}
static inline bool named(const Self *s, const Name &k)
{
    return equal(s->name.a, k.a) && equal(s->name.b, k.b);
}
static inline bool missing(void *x, const Name &n)
{
    s32 r = (u8)func_003713F8(x, n);
    return r ^ 1;
}

extern "C" void func_006183BC(Self *self)
{
    bool on = true;
    func_0026ED90(self);
    self->fC = false;
    self->fD = false;
    self->fE = false;
    self->f10 = 0;
    s32 a;
    func_0020AD90(&a, 1, 2, 5, 0);
    entities_setRunningKinds(a);
    Object *o = getPlayer();
    Player *p = player(o);
    p->vt[2](p, 1, 0);
    const Name &name = self->name;
    if (hasName(self)) {
        func_0038872C(self->handle, name);
        if (named(self, Octaword_fromText(D_0071D5C8))) {
            void *x = func_002716BC();
            if (missing(x, Octaword_fromText(D_0071DDB0))) {
                func_003887E8(self->handle, D_0071D288, D_0071DDC0);
                self->fD = on;
                self->fE = on;
            }
        } else if (named(self, Octaword_fromText(D_0071D5F0))) {
            self->fD = on;
        }
    }
}
