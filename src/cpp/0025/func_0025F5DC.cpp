#include "common.h"

/* Creates the motion that a table entry describes. Layouts and names are inferred from the accesses. */
struct Motion {
    void **vt;
    Motion(void **v) : vt(v) {}
};

/* Vtable of the motion made from two words of the entry. */
extern "C" void *D_006AF4D8[];

struct EntryMotion : Motion {
    s32 word28;
    s32 word34;
    EntryMotion(s32 a, s32 b) : Motion(D_006AF4D8), word28(a), word34(b) {}
};

struct MotionHandle {
    Motion *motion;
};

struct MotionTable;

extern "C" {
MotionTable *func_0025F0CC();
s32 func_0025F230(MotionTable *, u32) throw();
s32 func_0025F2E0(MotionTable *, u32);
s32 func_0025F300(MotionTable *, u32);
s32 func_0025F4A8(MotionTable *, u32) throw();
Motion *func_00265884(s32);
void func_0025F5DC(MotionHandle *, u32);
}

void func_0025F5DC(MotionHandle *out, u32 id)
{
    MotionTable *table = func_0025F0CC();
    switch (func_0025F2E0(table, id)) {
    case 0:
        out->motion = new EntryMotion(func_0025F230(table, id), func_0025F4A8(table, id));
        break;
    case 1:
        out->motion = func_00265884(func_0025F300(table, id));
        break;
    }
}

struct IndexPair {
    u16 first, second;
};

extern "C" {
void func_003AB830(void *, void *, const IndexPair *);
void func_0025F6A4(void *, void *, const IndexPair *);
}

/* Swaps the first two arguments and passes the pair 1, 0 when the caller gives none. Nothing calls it. */
void func_0025F6A4(void *matrices, void *transform, const IndexPair *indices)
{
    IndexPair usual;
    if (!indices) {
        usual.second = 0;
        usual.first = 1;
        indices = &usual;
    }
    func_003AB830(transform, matrices, indices);
}
