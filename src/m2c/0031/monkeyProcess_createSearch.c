#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new();
extern M2C_UNK monkey_SearchProcess_vtable;

typedef struct {
    void *vt;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Obj316328;

void *monkeyProcess_createSearch(s32 arg0) {
    Obj316328 *p = operator_new(0x14);
    p->a = arg0;
    p->vt = &monkey_SearchProcess_vtable;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    return p;
}
