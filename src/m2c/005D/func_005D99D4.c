#include "common.h"

typedef struct Obj Obj;
typedef struct {
    void *f0;
    void *f4;
    void *(*find)(Obj *, u128);
} ObjVtbl;
struct Obj {
    ObjVtbl *vt;
    u8 pad4[0xA4];
    s32 count;
};

extern const u128 D_00718280;
void func_003762EC(void *);
void func_0037640C(void *);

void func_005D99D4(Obj *self)
{
    if (self->count == 0) {
        func_003762EC(self->vt->find(self, D_00718280));
    }
    self->count++;
    func_0037640C(self->vt->find(self, D_00718280));
}
