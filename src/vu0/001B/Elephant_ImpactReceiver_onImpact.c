#include "common.h"
#include "name_compare.h"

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

void Matrix_construct(Transform *);
s32 Puppet_getMarkMatrixByName(Origin *, u128 *, Transform *);
void *enemy_System_findImpact(u128 *, int);
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct(List *);

extern u128 D_006D6380, D_006D6390, D_006D63A0, D_00735B30[];
extern signed char D_00735B10;
void *ElephantThrow_getImpactHit(void *, float);
void cameras_shake(float, float, float, float);

/* For an IMPACT motion event with a valid name and mark, sends a hit to each matching object within range and shakes
 * the camera. */
void Elephant_ImpactReceiver_onImpact(Handler *self, Event *ev, Arg *args)
{
    Frame f;
    if (differentName(ev->name, D_006D6380)) return;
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
    if (!Puppet_getMarkMatrixByName(self->owner->slots[8], second, &f.tr)) return;
    Data *data = enemy_System_findImpact(first, 1);
    FoundObjects_constructInSphere(&f.list, f.tr.data[3], data->radius, (void *)self->owner->id, 4);
    void *message = ElephantThrow_getImpactHit((u8 *)self->owner + 0x5B0, data->value);
    int k;
    for (k = 0; k < f.list.count; ++k) {
        cameras_shake(1, 10, 1, 0);
        Pair *p = (Pair *)(sizeof(Pair)*k + (unsigned)f.list.pairs);
        Target *t = p->obj;
        t->vt[6](t, self->owner->id, p->value, message);
    }
    EntityHitList_destruct(&f.list);
}
