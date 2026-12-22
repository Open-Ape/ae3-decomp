#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800();                       /* extern */
void func_0056EE04(void *, s32);                 /* extern */

void *func_003153A0(s32 arg0) {
    void *p = func_0041B800(0x20);
    func_0056EE04(p, arg0);
    return p;
}
