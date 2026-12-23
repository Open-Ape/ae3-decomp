#include "common.h"

struct Name;
struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

/* The fallback copies four rows from the linked object at +0x50. */
struct Link {
    u8 pad[0x50];
    Matrix_00277E6C current;
};
struct Model {
    u8 pad[0x1C];
    Link *link;
    u8 pad20[0x156];
    u8 flag;
};

extern "C" {
s32 func_00275ED4(void *, s32);
void *func_00268AA4(void *);
void func_00441F40(void *);
s32 func_002564AC(void *, const void *key, void *);
}

inline Matrix_00277E6C::Matrix_00277E6C(void *object, const void *key)
{
    Model *m = (Model *)object;
    if (m->flag && !func_00275ED4(m, 1)) {
        *this = m->link->current;
    } else {
        void *model = func_00268AA4(m->link);
        func_00441F40(this);
        func_002564AC(model, key, this);
    }
}

/* The matrix is a returned structure: the path that copies it leaves its address in v0. The other path ends with a jump
   to func_002564AC and leaves the flag of that function (0 when the node is missing) there. No caller reads v0. */
extern "C" Matrix_00277E6C func_00277E6C(void *m, const Name &key)
{
    return Matrix_00277E6C(m, &key);
}
