#include "m2c_ee_packed.h"

/* matching device: test the packed comparison in the low 64 bits. */
static inline s32 equalZero(s128 v)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

/* Field roles inferred from the settings copy, path sample and child initialization. */
struct Name {
    s128 lo, hi;
};
struct Settings {
    Name first, second, child, fourth, path;
    f32 pad[2], height;
    u8 padAC[0x14];
    Name effect;
    u8 padE0[0x10];
};
struct Pose { s128 data[7]; };
struct Child { u8 pad[0x30]; u8 active; };
struct Self {
    const char *vt;
    u8 pad[0x54];
    f32 timerA, timerB;
    Settings settings;
    s32 id;
    void *handle;
    f32 height, speed, gravity;
    Pose pose;
    u8 active;
    s32 state;
    u8 visible;
    Child *child;
    Pose second;
    u8 pad260[0x10];
    f32 timerC;
    void *item, *effect;
    s32 count, key, value;
    u8 pad288[8];
    const char *meta;
    s128 data;
    s32 state2B0, enabled;
    f32 scale, weight;
    s32 first, last;
    bool noEffect() const { return equalZero(settings.effect.lo) && equalZero(settings.effect.hi); }
};

extern "C" {
extern const char D_006B4368[], D_00715C20[], D_00715C28[], D_006A3298[],
    D_00715C38[], D_00715C48[];
extern Name D_00715C00;
extern const f32 D_00715C4C, D_00715C50, D_00715C54;
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
void func_0037A6DC(f32 *, f32);
void func_00379864(Pose *);
void func_0035AB88(Name *, const char *);
s32 func_00208F2C(const Name *);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(void *, s32);
s128 func_005BD628(Self *, f32);
void *func_0037A1CC(Pose *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
Child *func_0027F8CC(void *, const Name *, void *, s32);
void func_00267F8C(Child *, void *);
void func_003851B8(void *, const Name &);
void func_0037C0D8(const char *);
s32 func_0037BA5C(const char *, s32);

/* matching device: inline the copy to keep t2 through t5 live. Finish all four
 * writes before fetching the next four doublewords of the settings block. */
static inline __attribute__((always_inline)) void copy32(volatile u64 *dst, const volatile u64 *src, int offset)
{
    register u64 a asm("t2") = src[offset + 0];
    register u64 b asm("t3") = src[offset + 1];
    register u64 c asm("t4") = src[offset + 2];
    register u64 d asm("t5") = src[offset + 3];
    dst[offset + 0] = a;
    dst[offset + 1] = b;
    dst[offset + 2] = c;
    dst[offset + 3] = d;
    asm("" ::: "memory");
}

void func_005BD314(Self *self, const Settings *settings)
{
    Name key, name;
    func_0020AE70(self, D_00715C20, sizeof(Self), &settings->second, 5);
    self->vt = D_006B4368;
    func_0037A6DC(&self->timerA, 0.0f);
    func_0037A6DC(&self->timerB, 0.0f);

    /* matching device: keep the three 64-byte copies separate from the
     * 48-byte tail so the gravity address can straddle the tail loads. */
    volatile u64 *dst = (volatile u64 *)&self->settings;
    const volatile u64 *src = (const volatile u64 *)settings;
    const volatile u64 *end = src + 24;
    do {
        copy32(dst, src, 0);
        copy32(dst, src, 4);
        src += 8;
        dst += 8;
    } while (src != end);

    f32 zero;
    /* matching device: reserve t5 for the high half of the -0.06f address. */
    register const f32 *gravity asm("t5");
    asm volatile("lui %0,%%hi(%1)" : "=r"(gravity) : "i"(&D_00715C4C));
    {
        /* matching device: the tail uses t6 in place of the reserved register. */
        register u64 a asm("t6") = src[0];
        register u64 b asm("t2") = src[1];
        register u64 c asm("t3") = src[2];
        register u64 d asm("t4") = src[3];
        dst[0] = a;
        dst[1] = b;
        dst[2] = c;
        dst[3] = d;
    }
    {
        /* matching device: hold the last doubleword in t2 across the float setup. */
        register u64 a asm("t6") = src[4];
        register u64 b asm("t2") = src[5];
        dst[4] = a;
        /* matching device: complete the address and restore the shared zero before the last store. */
        asm volatile("addiu %0,%0,%%lo(%1)" : "+r"(gravity) : "i"(&D_00715C4C));
        asm volatile("mtc1 $0,%0" : "=f"(zero));
        self->gravity = *gravity;
        dst[5] = b;
    }
    func_00379864(&self->pose);
    self->active = 0;
    self->state = 0;
    self->visible = 0;
    func_00379864(&self->second);
    func_0037A6DC(&self->timerC, zero);
    self->item = 0;
    self->effect = 0;
    self->count = 0;
    func_0035AB88(&key, D_00715C28);
    self->key = func_00208F2C(&key);

    /* matching device: pair the 1.0f address in t6 with the adjacent state reset. */
    register const f32 *one asm("t6");
    asm("la %0,%2\n\tsw $0,%1" : "=&r"(one), "=m"(self->state2B0) : "i"(&D_00715C50));
    self->meta = D_006A3298;
    self->data = 0;
    self->enabled = 1;
    self->weight = self->scale = *one;
    self->first = 0;
    self->last = 0;

    self->id = func_0025F14C(func_0025F0CC(), &self->settings.path);
    void *handle = ::operator new(4);
    func_0025F5DC(handle, self->id);
    self->handle = handle;
    s128 sample = func_005BD628(self, zero);
    /* matching device: keep the height in f1 while moving the rotated Y word
     * through t2 into f0. The early clobber keeps the sample in v0. */
    f32 height = self->settings.height;
    register s32 bits asm("t2");
    register f32 y asm("$f0");
    asm("sll %0,%1,0" : "=&r"(bits) : "r"(m2c_ee_prot3w(sample)));
    asm("mtc1 %1,%0" : "=f"(y) : "r"(bits));

    /* matching device: load the 10.0f address in t3 before resetting speed. */
    register const f32 *offset asm("t3");
    asm volatile("la %0,%1" : "=r"(offset) : "i"(&D_00715C54));
    asm volatile("swc1 %1,%0" : "=m"(self->speed) : "f"(zero));
    /* matching device: reuse f0 and f1 for the sum and the final offset. */
    f32 sum = y + height;
    register f32 extra asm("$f1") = *offset;
    self->height = sum + extra;

    void *matrix = func_0037A1CC(&self->pose);
    void *registry = func_00281870();
    key = D_00715C00;
    void *owner = func_0028197C(registry, key);
    self->child = func_0027F8CC(owner, &self->settings.child, matrix, 0);
    func_00267F8C(self->child, func_0037A1CC(&self->pose));
    self->child->active = 0;
    if (!self->noEffect()) {
        func_0035AB88(&name, D_00715C38);
        key = self->settings.effect;
        void *effect = ::operator new(0x30);
        func_003851B8(effect, key);
        self->effect = effect;
    } else {
        self->effect = 0;
    }
    func_0037C0D8(D_00715C20);
    self->value = func_0037BA5C(D_00715C48, 10);
}
}
