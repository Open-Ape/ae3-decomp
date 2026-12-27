#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 name; int pad[2], count; } Event;
typedef struct { u128 name, data[2]; } Arg;
typedef struct { int (**vt)(); char pad[44]; Vec pos; } Target;
typedef struct { Target *obj; int value; } Pair;
typedef struct { Pair *pairs; int count; int pad[2]; } List;
typedef struct { u128 data[4]; } Transform;
typedef struct { u128 bits; u128 other; float amount; u128 name; long serial; } Message;
typedef struct { Transform tr; List list; Message msg; } Frame;
typedef struct { char pad[64]; u128 pos; u128 aim; } Origin;
typedef struct { int pad, id; Origin *slots[13]; } Owner;
typedef struct { int pad; Owner *owner; } Handler;
typedef struct { int pad[8]; float radius; int value; } Data;

void Matrix_construct(Transform *);
s32 Puppet_getMarkMatrixByName(Origin *, u128 *, Transform *);
void *enemy_System_findImpact(u128 *, int);
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct(List *);

extern u128 D_006CEFA0, D_006CEFB0, D_006CEFC0, D_007321C0[];
extern signed char D_007320B0;
extern long D_006A2F28;
int isPlayer(Target *);


static inline void send(Target *t, int id, int value, Message *m, u128 bits, float amount)
{
    long serial = D_006A2F28++;
    m->bits = bits;
    m->other = 0;
    m->amount = amount;
    m->name = 0;
    m->serial = serial;
    t->vt[6](t, id, value, m);
}

/* For a valid impact event, checks the named puppet mark and sends a hit to the first player found within the
 * configured radius. */
void GroundBehavior_ImpactReceiver_onImpact(Handler *self, Event *ev, Arg *args)
{
    Frame f;
    if (differentName(ev->name, D_006CEFA0)) return;
    if (!D_007320B0) {
        D_007321C0[0] = D_006CEFB0;
        D_007321C0[1] = D_006CEFC0;
        D_007320B0 = 1;
    }
    int i, j, mask = 0;
    u128 *first = 0, *second = 0;
    int count = ev->count;
    for (i = 0; i < count; ++i) {
        for (j = 0; j < 2; ++j) {
            Arg *a = (Arg *)(sizeof(Arg)*i + (unsigned)args);
            u128 key = D_007321C0[j];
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
    if (!Puppet_getMarkMatrixByName(self->owner->slots[3], second, &f.tr)) return;
    Data *data = enemy_System_findImpact(first, 1);
    FoundObjects_constructInSphere(&f.list, f.tr.data[3], data->radius, (void *)self->owner->id, 4);
    int k;
    for (k = 0; k < f.list.count; ++k) {
        Target *t = ((Pair *)(sizeof(Pair)*k + (unsigned)f.list.pairs))->obj;
        if (isPlayer(t)) {
            send(t, self->owner->id, ((Pair *)(sizeof(Pair)*k + (unsigned)f.list.pairs))->value, &f.msg, self->owner->slots[3]->aim, data->value);
            break;
        }
    }
    EntityHitList_destruct(&f.list);
}
