#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800();                       /* extern */
void func_005698F8(void *, void *);                 /* extern */

void *func_003126A4(void *arg0) {
    void *p = func_0041B800(0x40);
    func_005698F8(p, arg0);
    return p;
}
