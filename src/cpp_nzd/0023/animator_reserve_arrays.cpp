/* Grows the posture and local matrix arrays of an animator to a whole number of alignment blocks. Layouts and most
   names are inferred from the accesses. */
#include "common.h"

struct Posture {
    u128 scale, rotation, position;
};

struct Matrix {
    u128 row[4];
};

struct Animator {
    u8 pad00[0x5C];
    s32 postureCapacity;
    Posture *postures;
    s32 localCapacity;
    Matrix *locals;

    void reservePostureArray(int count);
    void reserveLocalMtxArray(int count);
};

extern "C" {
extern const char D_006EA0A0[], D_006EA0C8[], D_006EA0D8[], D_006EA108[];
/* Allocation block size. */
s32 func_0036EEF8();
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
void func_004FC174(Animator *);
void func_004FC184(Animator *);
}

static inline s32 alignedCount(s32 count, s32 size, s32 alignment)
{
    s32 blocks = (count * size + alignment - 1) / alignment;
    return blocks * alignment / size;
}

void Animator::reservePostureArray(int count)
{
    if (postureCapacity < count) {
        if (postures)
            func_0036EDE8(postures);
        count = alignedCount(count, sizeof(Posture), func_0036EEF8());
        Posture *array = (Posture *)func_0036EDAC(count * sizeof(Posture), D_006EA0C8, D_006EA0A0);
        postureCapacity = count;
        postures = array;
        func_004FC174(this);
    }
}

void Animator::reserveLocalMtxArray(int count)
{
    if (localCapacity < count) {
        if (locals)
            func_0036EDE8(locals);
        count = alignedCount(count, sizeof(Matrix), func_0036EEF8());
        Matrix *array = (Matrix *)func_0036EDAC(count * sizeof(Matrix), D_006EA108, D_006EA0D8);
        localCapacity = count;
        locals = array;
        func_004FC184(this);
    }
}
