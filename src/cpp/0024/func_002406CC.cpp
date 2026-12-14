// Second constructor of the collision skeleton binding of func_002409A4 (same class): takes the model source and
// a skeleton, allocates one matrix per skeleton bone, maps each source bone to its skeleton index (-1 when it has
// none), and fills the matrices from a pose evaluated into a variable-length stack array.
// Retail keeps both constructor copies: the base-object one (C2) at 0x002406CC and the complete-object one (C1)
// at 0x00240838.
// Needed for the match: the clamp as a ternary whose second arm is cast to the 16-bit element type (a plain
// ternary gives movz, if/else gives two stores); the matrix pointer read before the first pose call.
#include "common.h"
typedef unsigned int size_t;

void *operator new[](size_t);

struct Vec4 {
    u128 v;
    Vec4() {}
};

struct Matrix {
    Vec4 x, y, z, w;
    Matrix() throw();
};

struct MatrixArray {
    Matrix *p;
    MatrixArray() {}
    void operator=(Matrix *q) { p = q; }
};

struct Pose {
    u128 row[4];
};

extern "C" {
s32 func_003A7D08(char *);
u16 func_003A8140(char *);
s32 func_003A7498(void *);
u32 func_003A74D8(void *);
s32 func_003A8148(char *, s32);
s32 func_003A7540(void *, s32);
void func_003AEEA8(void *, Pose *);
void func_003AEF08(void *, Matrix *, Pose *);
int func_003A8240(u8 *, const char *);
}

struct B_002409A4 {
    char *source;
    s16 ids[2];
    s32 wall;
    s32 count;
    MatrixArray matrices;
    B_002409A4(char *p, void *skeleton);
};

B_002409A4::B_002409A4(char *p, void *skeleton) : source(p)
{
    func_003A7D08(p);
    count = func_003A8140(p);
    func_003A7498(skeleton);
    matrices = new Matrix[func_003A74D8(skeleton)];
    for (int i = 0; i < count; ++i) {
        s32 bone = func_003A7540(skeleton, func_003A8148(p, (u16)i));
        ids[i] = bone < 0 ? -1 : (s16)bone;
    }
    Pose pose[count];
    Matrix *bind = matrices.p;
    func_003AEEA8(skeleton, pose);
    func_003AEF08(skeleton, bind, pose);
    wall = func_003A8240((u8 *)p, "coll_wall");
}
