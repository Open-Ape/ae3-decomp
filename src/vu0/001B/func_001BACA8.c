#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 name; int pad[2], count; } Event;
typedef struct { u128 name, data[2]; } Arg;
typedef struct { int (**vt)(); char pad[44]; Vec pos; } Target;
typedef struct { Target *obj; int value; } Pair;
typedef struct { Pair *pairs; int count; int pad[2]; } List;
typedef struct { u128 data[4]; } Transform;
typedef struct { Transform tr; List list; } Frame;
typedef struct { char pad[64]; Vec pos; } Origin;
typedef struct { int pad, id; Origin *slots[13]; } Owner;
typedef struct { int pad; Owner *owner; } Handler;
typedef struct { int pad[8]; float radius; int value; } Data;

void func_00441F40(Transform *);
s128 *func_00277D0C(Origin *, u128 *, Transform *);
void *func_0018A09C(u128 *, int);
void func_0028552C(void *, s128, void *, u8, f32);
void func_0044BE94(List *);

typedef int v4si __attribute__((vector_size(16)));
static inline int equal(u128 a, u128 b)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    int r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

static inline int different(u128 a, u128 b)
{
    int r;
    __asm__("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltu %0,$0,%0"
            : "=r"(r) : "r"(a), "r"(b));
    return r;
}

extern u128 D_006D6380, D_006D6390, D_006D63A0, D_00735B30[];
extern signed char D_00735B10;
void *func_001B6DE4(void *, float);
void func_0020C0F8(float, float, float, float);

void func_001BACA8(Handler *self, Event *ev, Arg *args)
{
    Frame f;
    if (different(ev->name, D_006D6380)) return;
    if (!D_00735B10) {
        D_00735B30[0] = D_006D6390;
        D_00735B30[1] = D_006D63A0;
        D_00735B10 = 1;
    }
    int i, j, mask = 0;
    u128 *first = 0, *second = 0;
    int count = ev->count;
    for (i = 0; i < count; ++i) {
        for (j = 0; j < 2; ++j) {
            Arg *a = (Arg *)(sizeof(Arg)*i + (unsigned)args);
            u128 key = D_00735B30[j];
            if (equal(key, a->name)) {
                int bit = 1 << j;
                if (mask & bit) continue;
                mask |= bit;
                switch (j) {
                case 0: first = a->data; break;
                case 1: second = a->data; break;
                }
                break;
            }
        }
    }
    if ((mask & 3) != 3) return;
    func_00441F40(&f.tr);
    if (!func_00277D0C(self->owner->slots[8], second, &f.tr)) return;
    Data *data = func_0018A09C(first, 1);
    func_0028552C(&f.list, f.tr.data[3], (void *)self->owner->id, 4, data->radius);
    void *message = func_001B6DE4((u8 *)self->owner + 0x5B0, data->value);
    int k;
    for (k = 0; k < f.list.count; ++k) {
        func_0020C0F8(1, 10, 1, 0);
        Pair *p = (Pair *)(sizeof(Pair)*k + (unsigned)f.list.pairs);
        Target *t = p->obj;
        t->vt[6](t, self->owner->id, p->value, message);
    }
    func_0044BE94(&f.list);
}
