#include "common.h"

typedef struct ReviveExEntity ReviveExEntity;
typedef struct {
    void *f0;
    void *f4;
    void *(*find)(ReviveExEntity *, u128);
} ObjVtbl;
struct ReviveExEntity {
    ObjVtbl *vt;
    u8 pad4[0xA4];
    s32 count;
};

extern const u128 D_00718280;
void func_003762EC(void *);
void func_0037640C(void *);

void ReviveExEntity_preDraw(ReviveExEntity *self)
{
    if (self->count == 0) {
        func_003762EC(self->vt->find(self, D_00718280));
    }
    self->count++;
    func_0037640C(self->vt->find(self, D_00718280));
}
