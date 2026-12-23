// func_002904A0 and func_00290568: constructor (base-object and complete-object copies) that asks the dispatcher
// for a block of four vectors and keeps a copy when exactly one block came back.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

void operator delete[](void *) throw();

struct Vec4 {
    u128 v;
    Vec4() {}
};

struct Result {
    Vec4 *data;
    s32 count;
};

extern "C" {
extern void **D_00691FD4;
extern void func_00244708(void **object, u128 a, u128 b, void *c, unsigned char d, void *e, unsigned char f);
}

struct B_002904A0 {
    Vec4 rows[3];
    u128 pos;
    bool valid;
    B_002904A0(u128 a, u128 b, void *e, s32 d, u8 f);
};

B_002904A0::B_002904A0(u128 a, u128 b, void *e, s32 d, u8 f)
{
    Result r;

    r.data = 0;
    r.count = 0;
    func_00244708(D_00691FD4, a, b, &r, d, e, f);
    if (r.count == 1) {
        for (s32 i = 0; i < 3; i++) {
            rows[i] = r.data[i];
        }
        pos = r.data[3].v;
        valid = true;
    } else {
        valid = false;
    }
    if (r.data) {
        delete[] r.data;
    }
}
