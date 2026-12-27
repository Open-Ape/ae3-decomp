/* The lookup key is two quadwords. Each matrix spans four quadwords at a 64-byte stride. */
#include "common.h"
#include "name_compare.h"
#include "game/entity/StationAkieEntity.h"

typedef struct { s128 a, b; } Name;
typedef struct { s128 a, b, c, d; } Matrix;
extern s128 D_0071DE20;
s32 Puppet_findNode(void *, const Name *, s32);
Matrix *Puppet_getMatrix(void *);
s32 Puppet_getNodeMatrices(void *);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, Matrix *, Matrix *);

s32 StationAkieEntity_getMatrix(StationAkieEntity *self, s128 key, Matrix *out) {
    Name name;
    Matrix m;
    s32 result;
    if (sameName(key, D_0071DE20)) {
        name.a = key;
        name.b = 0;
        s32 index = Puppet_findNode(self->actor, &name, 0);
        result = 0;
        if (index >= 0) {
            Matrix *base = Puppet_getMatrix(self->actor);
            Matrix *entry = (Matrix *)Puppet_getNodeMatrices(self->actor) + index;
            Matrix_construct(&m);
            Matrix_multiply(&m, base, entry);
            *out = m;
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}
