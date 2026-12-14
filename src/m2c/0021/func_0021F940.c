#include "common.h"

typedef struct {
    void *vtbl;
} Callback;

extern void *D_00647B90;
extern u8 D_006AE260[];
extern u8 D_006AE278[];
void func_0036D844(void *, Callback *);
void func_0036D5A8(void *);
void _ZdlPv(void *);
void func_004E3D9C(Callback *);

void func_0021F940(void) {
    Callback cb;
    void *table;
    cb.vtbl = D_006AE260;
    func_0036D844(D_00647B90, &cb);
    table = D_00647B90;
    if (table != 0) {
        func_0036D5A8(table);
        _ZdlPv(table);
    }
    D_00647B90 = 0;
    cb.vtbl = D_006AE278;
    func_004E3D9C(&cb);
}
