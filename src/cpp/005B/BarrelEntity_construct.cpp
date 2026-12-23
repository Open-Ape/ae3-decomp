#include "game/entity/BarrelEntity.h"
#include "m2c_ee_packed.h"

/* matching device: test the packed comparison in the low 64 bits. */
static inline s32 equalZero(s128 v)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

struct Name {
    s128 lo, hi;
};
struct Child { u8 pad[0x30]; u8 active; };

static inline bool noShape(const BarrelEntity *self)
{
    return equalZero(self->settings.shape.lo) && equalZero(self->settings.shape.hi);
}

extern "C" {
extern const char BarrelEntity_vtable[], D_00715C20[], D_00715C28[], D_006A3298[],
    D_00715C38[], D_00715C48[];
extern Name D_00715C00;
extern const f32 D_00715C4C, D_00715C50, D_00715C54;
void Entity_construct_base(BarrelEntity *, const char *, s32, const Name *, s32);
void Timer_set(f32 *, f32);
void func_00379864(BarrelEntityTransform *);
void Octaword_fromText(Name *, const char *);
s32 func_00208F2C(const Name *);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(void *, s32);
s128 func_005BD628(BarrelEntity *, f32);
void *func_0037A1CC(BarrelEntityTransform *);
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

void BarrelEntity_construct(BarrelEntity *self, const BarrelEntitySettings *settings)
{
    Name key, name;
    Entity_construct_base(self, D_00715C20, sizeof(BarrelEntity), (const Name *)&settings->name, 5);
    *(const char **)self = BarrelEntity_vtable;
    Timer_set(&self->hitTime, 0.0f);
    Timer_set(&self->pathTime, 0.0f);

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
    func_00379864(&self->transform);
    self->drawn = 0;
    self->frames = 0;
    self->broken = 0;
    func_00379864(&self->previous);
    Timer_set(&self->time, zero);
    self->f274 = 0;
    self->shape = 0;
    self->damage = 0;
    Octaword_fromText(&key, D_00715C28);
    self->reactions = (void *)func_00208F2C(&key);

    /* matching device: pair the 1.0f address in t6 with the adjacent state reset. */
    register const f32 *one asm("t6");
    asm("la %0,%2\n\tsw $0,%1" : "=&r"(one), "=m"(self->shake.active) : "i"(&D_00715C50));
    self->shake.vtable = D_006A3298;
    (s128 &)self->shake.offset = 0;
    self->shake.f24 = 1;
    self->shake.f2C = self->shake.f28 = *one;
    self->shake.f30 = 0;
    self->shake.f34 = 0;

    self->pathId = func_0025F14C(func_0025F0CC(), (const Name *)&self->settings.path);
    void *handle = ::operator new(4);
    func_0025F5DC(handle, self->pathId);
    self->path = handle;
    s128 sample = func_005BD628(self, zero);
    /* matching device: keep the height in f1 while moving the rotated Y word
     * through t2 into f0. The early clobber keeps the sample in v0. */
    f32 height = self->settings.radius;
    register s32 bits asm("t2");
    register f32 y asm("$f0");
    asm("sll %0,%1,0" : "=&r"(bits) : "r"(m2c_ee_prot3w(sample)));
    asm("mtc1 %1,%0" : "=f"(y) : "r"(bits));

    /* matching device: load the 10.0f address in t3 before resetting speed. */
    register const f32 *offset asm("t3");
    asm volatile("la %0,%1" : "=r"(offset) : "i"(&D_00715C54));
    asm volatile("swc1 %1,%0" : "=m"(self->fallSpeed) : "f"(zero));
    /* matching device: reuse f0 and f1 for the sum and the final offset. */
    f32 sum = y + height;
    register f32 extra asm("$f1") = *offset;
    self->height = sum + extra;

    void *matrix = func_0037A1CC(&self->transform);
    void *registry = func_00281870();
    key = D_00715C00;
    void *owner = func_0028197C(registry, key);
    self->model = func_0027F8CC(owner, (const Name *)&self->settings.model, matrix, 0);
    func_00267F8C((Child *)self->model, func_0037A1CC(&self->transform));
    ((Child *)self->model)->active = 0;
    if (!noShape(self)) {
        Octaword_fromText(&name, D_00715C38);
        key = (Name &)self->settings.shape;
        void *effect = ::operator new(0x30);
        func_003851B8(effect, key);
        self->shape = effect;
    } else {
        self->shape = 0;
    }
    func_0037C0D8(D_00715C20);
    self->hitPoints = func_0037BA5C(D_00715C48, 10);
}
}
