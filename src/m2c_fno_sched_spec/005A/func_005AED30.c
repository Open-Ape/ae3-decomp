/* matching device: -fno-sched-spec keeps the two conditional updates separate. */
#include "common.h"

typedef struct { s32 index[2]; } Pair;
typedef struct { u8 pad[4]; void *owner; } Actor;
typedef struct { u8 pad[0x20]; Actor *actor; } Self;
/* The ammo and limit arrays follow the indexed accesses in func_0026FAE8. */
typedef struct {
    u8 pad[0x84];
    s32 ammo[3], ammoMax[3];
} Status;

extern Status D_00649910;
extern const Pair D_00711160;
void func_0026FA44(Status *);
f32 func_0026FA78(Status *, f32);
void func_0026FAE8(Status *, s32, s32);
void func_0026FB14(Status *, s32, s32);
u8 *func_0029157C(void);
void func_00291738(u8 *);
void func_00324044(void *, f32);

void func_005AED30(Self *self)
{
    /* matching device: hold the receiver and status across the initial calls. */
    register Self *obj asm("s0") = self;
    register Status *p asm("s2") = &D_00649910;
    /* matching device: split the status address setup between t7 and s2. */
    __asm__("" : "+r"(p) : "m"(D_00649910) : "memory");
    s32 count = 1;
    u8 *saved = func_0029157C();
    func_0026FA78(p, 100.0f);
    func_0026FA44(p);
    func_00324044(obj->actor->owner, 1000.0f);

    Pair values = D_00711160;
    s32 *ptr = values.index;
    do {
        s32 index = *ptr++;
        /* matching device: preserve the scaled index across the limit update. */
        register s32 offset asm("s1") = index * 4;
        if (p->ammoMax[index] < 9)
            func_0026FB14(p, index, 9);
        /* matching device: form the new address in t7 using the saved offset. */
        __asm__("" : "+r"(offset));
        register u8 *entry asm("t7") = (u8 *)p + offset;
        if (*(s32 *)(entry + 0x84) < 3) {
            /* matching device: prepare the index in the branch delay slot. */
            register s32 value asm("a1") = index;
            __asm__ volatile("" : : "r"(value) : "memory");
            func_0026FAE8(p, value, 3);
        }
    } while (--count >= 0);
    func_00291738(saved);
}
