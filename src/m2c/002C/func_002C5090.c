#include "common.h"

typedef struct {
    void *vtbl;
} Callback;

extern u8 D_006B0648[];
extern void *D_00649D60;
void func_0027242C(void *, Callback *);

void func_002C5090(void) {
    Callback cb;
    cb.vtbl = D_006B0648;
    func_0027242C(D_00649D60, &cb);
}
