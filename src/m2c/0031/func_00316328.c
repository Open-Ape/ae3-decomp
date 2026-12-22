#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800();                       /* extern */
extern M2C_UNK D_006B15C0;

typedef struct {
    void *vt;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Obj316328;

void *func_00316328(s32 arg0) {
    Obj316328 *p = func_0041B800(0x14);
    p->a = arg0;
    p->vt = &D_006B15C0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    return p;
}
