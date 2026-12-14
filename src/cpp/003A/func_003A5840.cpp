// func_003A5840 and func_003A58E4: copy constructor (base-object and complete-object copies) of a block of sixteen
// 4x4 matrices with a small header. (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

struct Name {
    u128 a, b;
};

struct Vec4 {
    u128 v;
    Vec4() {}
};

struct Matrix {
    Vec4 x, y, z, w;
    Matrix() {}
};

struct B_003A5840 {
    Name name;
    bool f20;
    s32 f24;
    bool f28;
    bool f29;
    u128 f30;
    Matrix m[16];
    B_003A5840(B_003A5840 &o);
};

B_003A5840::B_003A5840(B_003A5840 &o) : name(o.name), f20(o.f20), f24(o.f24), f28(o.f28), f29(o.f29)
{
    f30 = o.f30;
    for (s32 i = 0; i < 16; i++) {
        m[i].x = o.m[i].x;
        m[i].y = o.m[i].y;
        m[i].z = o.m[i].z;
        m[i].w = o.m[i].w;
    }
}
