#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103310();                         /* extern */
void *func_0041B800();                       /* extern */
extern M2C_UNK D_006AFA08;

typedef struct { void *vt; s32 a; s32 b; } S00522F04;
void *func_00522F04(S00522F04 *arg0) {
    S00522F04 *p = func_0041B800(0xC);
    p->b = 0;
    p->a = arg0->a;
    p->vt = &D_006AFA08;
    func_00103310(0);
    return p;
}
