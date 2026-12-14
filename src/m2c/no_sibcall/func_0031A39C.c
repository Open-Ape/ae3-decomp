#include "common.h"

typedef struct {
    void *vtbl;
} Object;

extern Object D_00741918;
extern u8 D_006B1910[];
void func_0024B92C(Object *);

void func_0031A39C(void) {
    D_00741918.vtbl = D_006B1910;
    func_0024B92C(&D_00741918);
}
