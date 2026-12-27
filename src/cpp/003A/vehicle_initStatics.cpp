/* Static construction of two default names and a table of nine value and type pairs. */
#include "common.h"

struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 v) { q = v; }
};

/* A fixed 32-byte name, copied one quadword at a time. */
struct Name {
    s128 q[2];
    Name() {}
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    Name &operator=(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; return *this; }
};

/* Field names are inferred from the values. */
struct Entry {
    Vec4 value;
    s32 type;
};

extern "C" {
extern Name D_00745F40;
extern Name D_00745F60;
extern const Name D_00720040; /* "tank_right" */
extern const Name D_00720060; /* "tank_left" */
extern Entry D_0069A080[9];
extern const s128 D_00720080, D_00720090, D_007200A0, D_007200B0, D_007200C0;
extern const s128 D_007200D0, D_007200E0, D_007200F0, D_00720100;
void vehicle_initStatics(s32 init, s32 priority);
}

/* Constructs a table entry in place, as the initializer of a global array does. */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

void vehicle_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        /* matching device: one expression, so that every entry keeps its own temporary. */
        D_00745F40 = D_00720040,
        D_00745F60 = D_00720060,
        new (&D_0069A080[0]) Entry((Entry){ Vec4(D_00720080), 1 }),
        new (&D_0069A080[1]) Entry((Entry){ Vec4(D_00720090), 1 }),
        new (&D_0069A080[2]) Entry((Entry){ Vec4(D_007200A0), 1 }),
        new (&D_0069A080[3]) Entry((Entry){ Vec4(D_007200B0), 2 }),
        new (&D_0069A080[4]) Entry((Entry){ Vec4(D_007200C0), 1 }),
        new (&D_0069A080[5]) Entry((Entry){ Vec4(D_007200D0), 1 }),
        new (&D_0069A080[6]) Entry((Entry){ Vec4(D_007200E0), 4 }),
        new (&D_0069A080[7]) Entry((Entry){ Vec4(D_007200F0), 3 }),
        new (&D_0069A080[8]) Entry((Entry){ Vec4(D_00720100), 2 });
    }
}
