#include "common.h"

typedef struct {
    void *vtbl;
    _Bool flag;
} Callback;

extern u8 D_006AD908[];
void func_0027242C(void *, Callback *);

void func_002077D8(void *list) {
    Callback cb;
    cb.flag = 1;
    cb.vtbl = D_006AD908;
    func_0027242C(list, &cb);
}
