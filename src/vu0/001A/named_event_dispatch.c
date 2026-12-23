#include "common.h"
#include "mmi.h"

/* Provisional layouts. Each handler requires two distinct named arguments.
 * The owner slot selects the origin used for the query and the displacement.
 * Empty asm constraints preserve the EE compiler's load and dispatch order. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 name; int pad[2], count; } Event;
typedef struct { u128 name, data[2]; } Arg;
typedef struct { void (**vt)(); char pad[44]; Vec pos; } Target;
typedef struct { Target *obj; int value; } Pair;
typedef struct { Pair *pairs; int count; int pad[2]; } List;
typedef struct { u128 bits; u128 other; float amount; u128 name; volatile long serial; } Message;
typedef struct { u128 data[4]; } Transform;
typedef struct { Transform tr; List list; Message msg; } Frame;
typedef struct { char pad[64]; Vec pos; } Origin;
typedef struct { int pad, id; Origin *slots[13]; } Owner;
typedef struct { int pad; Owner *owner; } Handler;
typedef struct { int pad[8]; float radius; int value; } Data;

extern u128 D_006D2950, D_006D2960, D_006D2970, D_006D2980;
extern signed char D_00733580;
extern u128 D_00733590[];
extern u128 D_006D38F0, D_006D3900, D_006D3910, D_006D3920;
extern signed char D_00734080;
extern u128 D_00734090[];
extern u128 D_006D4800, D_006D4810, D_006D4820, D_006D4830;
extern signed char D_007349D8;
extern u128 D_00734A00[];
extern u128 D_006D5180, D_006D5190, D_006D51A0, D_006D51B0;
extern signed char D_00735148;
extern u128 D_00735180[];
extern u128 D_006CE590, D_006CE5A0, D_006CE5B0, D_006CE5C0;
extern signed char D_00732050;
extern u128 D_00732060[];
extern u128 D_006D14E0, D_006D14F0, D_006D1500, D_006D1510;
extern signed char D_00732C10;
extern u128 D_00732C20[];
extern volatile long D_006A2F28;
void func_00441F40(Transform *);
int func_00277D0C(Origin *, u128 *, Transform *);
Data *func_0018A09C(u128 *, int);
void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94(List *);

static inline int different(u128 a, u128 b)
{
    int r;
    __asm__("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltu %0,$0,%0"
            : "=r"(r) : "r"(a), "r"(b));
    return r;
}

#define SEND_DELTA(slot) \
        Target *t = p->obj; \
        register Vec v asm("vf2") = t->pos; \
        Vec delta = __builtin_mips5900_vsub(15, v, self->owner->slots[slot]->pos, v); \
        int id = self->owner->id; \
        register void (*visit)() __asm__("v0") = t->vt[6]; \
        int val = p->value; \
        f.msg.bits = (u128)delta; \
        visit(t, id, val, &f.msg);

#define SEND_UNIT(slot) \
        register Target *t asm("a0") = p->obj; \
        register Vec v asm("vf2") = t->pos; \
        Vec delta = __builtin_mips5900_vsub(15, v, self->owner->slots[slot]->pos, v); \
        Vec len = __builtin_mips5900_vmul(15, delta, delta, delta); \
        len = __builtin_mips5900_vaddbc(11, len, len, 2, len); \
        len = __builtin_mips5900_vaddbc(15, len, len, 4, len); \
        __asm__ volatile("vrsqrt Q,$vf0w,%1x\n\tvwaitq\n\tvmulq.xyzw %0,%0,Q" : "+j"(delta) : "j"(len)); \
        void (**vt)() = t->vt; \
        __asm__ volatile("" : "+r"(vt)); \
        int id = self->owner->id; \
        __asm__ volatile("" : "+r"(id)); \
        Message *msg = &f.msg; \
        __asm__ volatile("" : "+r"(msg)); \
        register void (*visit)() __asm__("v0") = vt[6]; \
        int val = p->value; \
        f.msg.bits = (u128)delta; \
        visit(t, id, val, msg);

#define DEFINE_EVENT(fn, slot, send, ready, keys, eventName, keyA, keyB, messageName) \
void fn(Handler *self, Event *ev, Arg *args) \
{ \
    Frame f; \
    if (different(ev->name, eventName)) return; \
    if (!ready) { \
        keys[0] = keyA; \
        keys[1] = keyB; \
        ready = 1; \
    } \
    int i, j, mask = 0; \
    u128 *first = 0, *second = 0; \
    int count = ev->count; \
    for (i = 0; i < count; ++i) { \
        for (j = 0; j < 2; ++j) { \
            Arg *a = (Arg *)(sizeof(Arg)*i + (unsigned)args); \
            register u128 key __asm__("t7") = keys[j]; \
            if (EQ128(key, a->name)) { \
                int bit = 1 << j; \
                __asm__("" : "+r"(bit)); \
                if (mask & bit) continue; \
                mask |= bit; \
                switch (j) { \
                case 0: first = a->data; break; \
                case 1: second = a->data; break; \
                } \
                break; \
            } \
        } \
    } \
    if ((mask & 3) != 3) return; \
    func_00441F40(&f.tr); \
    if (!func_00277D0C(self->owner->slots[slot], second, &f.tr)) return; \
    Data *data = func_0018A09C(first, 1); \
    func_0028552C(&f.list, f.tr.data[3], data->radius, (void *)self->owner->id, 4); \
    f.msg.bits = 0; \
    f.msg.other = 0; \
    f.msg.amount = data->value; \
    f.msg.name = messageName; \
    long serial = D_006A2F28++; \
    f.msg.serial = serial; \
    int k; \
    for (k = 0; k < f.list.count; ++k) { \
        Pair *p = (Pair *)(sizeof(Pair)*k + (unsigned)f.list.pairs); \
        __asm__("" : "+r"(p)); \
        send(slot) \
    } \
    func_0044BE94(&f.list); \
}

DEFINE_EVENT(func_0019D8DC, 5, SEND_DELTA, D_00733580, D_00733590,
             D_006D2950, D_006D2960, D_006D2970, D_006D2980)
DEFINE_EVENT(func_001A56E0, 2, SEND_DELTA, D_00734080, D_00734090,
             D_006D38F0, D_006D3900, D_006D3910, D_006D3920)
DEFINE_EVENT(func_001AE2AC, 12, SEND_DELTA, D_007349D8, D_00734A00,
             D_006D4800, D_006D4810, D_006D4820, D_006D4830)
DEFINE_EVENT(func_001B26FC, 7, SEND_DELTA, D_00735148, D_00735180,
             D_006D5180, D_006D5190, D_006D51A0, D_006D51B0)
DEFINE_EVENT(func_00172564, 11, SEND_UNIT, D_00732050, D_00732060,
             D_006CE590, D_006CE5A0, D_006CE5B0, D_006CE5C0)
DEFINE_EVENT(func_0019068C, 6, SEND_UNIT, D_00732C10, D_00732C20,
             D_006D14E0, D_006D14F0, D_006D1500, D_006D1510)
