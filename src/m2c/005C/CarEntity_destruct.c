#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
s32 func_00281870(void);
s32 func_0028197C(s32, QuadwordPair);
void func_002801EC(s32, s32);
void func_00381320(void *);
void func_005CAF5C(void *);
void func_005CB984(void *);
void func_003724A0(void *);
extern QuadwordPair D_00717220;
extern char CarEntity_vtable[];
extern char Entity_vtable[];

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    QuadwordPair t;
    s32 r;
    s32 i;
    void *o;
    void **p;

    M2C_FIELD(arg0, void **, 0) = CarEntity_vtable;
    r = func_00281870();
    t = D_00717220;
    func_002801EC(func_0028197C(r, t), M2C_FIELD(arg0, s32 *, 0x1C0));
    if (M2C_FIELD(arg0, void **, 0x29C) != NULL) {
        _ZdlPv(M2C_FIELD(arg0, void **, 0x29C));
    }
    p = (void **)((u8 *)arg0 + 0x2A0);
    for (i = 3; i >= 0; i--) {
        _ZdlPv(*p);
        p++;
    }
    o = M2C_FIELD(arg0, void **, 0x294);
    if (o != NULL) {
        func_00381320(o);
        _ZdlPv(o);
    }
    func_005CAF5C((u8 *)arg0 + 0x2D8);
    func_005CB984((u8 *)arg0 + 0x5C);
    func_003724A0((u8 *)arg0 + 0x58);
    M2C_FIELD(arg0, void **, 0) = Entity_vtable;
    if (release)
        _ZdlPv(arg0);
}

void CarEntity_destruct(void *arg0) {
    destroy(arg0, 0);
}

void CarEntity_delete(void *arg0) {
    destroy(arg0, 1);
}
