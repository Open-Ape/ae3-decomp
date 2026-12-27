#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 name; int pad[2], count; } Event;
typedef struct { u128 name, data[2]; } Arg;
typedef struct { int (**vt)(); char pad[44]; Vec pos; } Target;
typedef struct { Target *obj; int value; } Pair;
typedef struct { Pair *pairs; int count; int pad[2]; } List;
typedef struct { u128 bits; u128 other; float amount; u128 name; long serial; } Message;
typedef struct { u128 data[4]; } Transform;
typedef struct { Transform tr; List list; Message msg; } Frame;
typedef struct { char pad[64]; Vec pos; } Origin;
typedef struct State { int (**vt)(struct State *); } State;
typedef struct { int pad, id; Origin *slots[13]; char pad2[0x648 - 0x3C]; int queue; State *state; } Owner;
typedef struct { int pad; Owner *owner; } Handler;
typedef struct { int pad[8]; float radius; int value; } Data;

extern const u128 D_006D3260, D_006D3270, D_006D3280, D_006D3290;
extern signed char D_00733B98;
extern u128 D_00733BB0[];
extern long D_006A2F28;
void Matrix_construct(Transform *);
s32 Puppet_getMarkMatrixByName(Origin *, u128 *, Transform *);
Data *enemy_System_findImpact(u128 *, int);
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct(List *);
void enemy_ActionMachine_dispatch(int *, int);

static inline int is1(int h) { return h == 1; }

static inline Vec normalize(Vec v)
{
    register Vec vz asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    float inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline void init(Message *m, float amount, u128 name)
{
    long serial;
    m->bits = 0;
    m->other = 0;
    m->amount = amount;
    m->name = name;
    serial = D_006A2F28++;
    m->serial = serial;
}

/* For a named impact at a valid mark, sends outward hits to nearby targets and requests hammer spin completion if a
 * target returns one during the spin. */
void PowerLoader_ImpactReceiver_onImpact(Handler *self, Event *ev, Arg *args)
{
    Frame f;
    if (differentName(ev->name, D_006D3260)) return;
    if (!D_00733B98) {
        D_00733BB0[0] = D_006D3270;
        D_00733BB0[1] = D_006D3280;
        D_00733B98 = 1;
    }
    int i, j, mask = 0;
    u128 *first = 0, *second = 0;
    int count = ev->count;
    for (i = 0; i < count; ++i) {
        for (j = 0; j < 2; ++j) {
            Arg *a = (Arg *)(sizeof(Arg)*i + (unsigned)args);
            u128 key = D_00733BB0[j];
            if (sameName(key, a->name)) {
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
    Matrix_construct(&f.tr);
    if (!Puppet_getMarkMatrixByName(self->owner->slots[6], second, &f.tr)) return;
    Data *data = enemy_System_findImpact(first, 1);
    FoundObjects_constructInSphere(&f.list, f.tr.data[3], data->radius, (void *)self->owner->id, 4);
    init(&f.msg, data->value, D_006D3290);
    int k;
    for (k = 0; k < f.list.count; ++k) {
        Pair *p = (Pair *)(sizeof(Pair)*k + (unsigned)f.list.pairs);
        Target *t = p->obj;
        Vec v = t->pos;
        Vec delta = __builtin_mips5900_vsub(15, v, self->owner->slots[6]->pos, v);
        delta = normalize(delta);
        f.msg.bits = (u128)delta;
        int hit = t->vt[6](t, self->owner->id, p->value, &f.msg);
        int *q = &self->owner->queue;
        if (((State *)q[1])->vt[2](self->owner->state) == 1 && is1(hit)) enemy_ActionMachine_dispatch(&self->owner->queue, 2);
    }
    EntityHitList_destruct(&f.list);
}
