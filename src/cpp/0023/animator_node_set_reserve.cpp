/* Grows the joint and local matrix arrays of a node set. Layouts and most names are inferred from the accesses. */
#include "common.h"

struct Name {
    u128 word[2];
    Name &operator=(const Name &other)
    {
        word[0] = other.word[0];
        word[1] = other.word[1];
        return *this;
    }
};

struct Joint {
    Name name;
    s32 parent;
};

struct Matrix {
    u128 row[4];
};

struct Animator {
    struct NodeSet {
        void *owner;
        s32 count;
        s32 capacity;
        bool flag;
        Joint *joints;
        Matrix *locals;

        void reserve(int newCapacity);
    };
};

extern "C" {
extern const char D_006EA1B8[], D_006EA1E0[], D_006EA1F8[];
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
}

static inline void copyMatrices(Matrix *to, const Matrix *from, s32 count)
{
    for (s32 i = 0; i < count; i++)
        *to++ = *from++;
}

void Animator::NodeSet::reserve(int newCapacity)
{
    if (capacity < newCapacity) {
        Joint *newJoints = (Joint *)func_0036EDAC(newCapacity * sizeof(Joint), D_006EA1E0, D_006EA1B8);
        for (s32 i = 0; i < count; i++)
            newJoints[i] = joints[i];
        func_0036EDE8(joints);
        joints = newJoints;
        capacity = newCapacity;
        if (locals) {
            Matrix *newLocals = (Matrix *)func_0036EDAC(newCapacity * sizeof(Matrix), D_006EA1F8, D_006EA1B8);
            copyMatrices(newLocals, locals, count);
            func_0036EDE8(locals);
            locals = newLocals;
        }
    }
}
