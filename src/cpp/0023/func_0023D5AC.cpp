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
    Joint(const Name &n, s32 parentIndex) : name(n), parent(parentIndex) {}
};

struct Matrix {
    f32 m[4][4];
} __attribute__((aligned(16)));

namespace Animator {
struct NodeSet {
    void *owner;
    s32 count;
    s32 capacity;
    bool flag;
    Joint *joints;
    Matrix *locals;

    void createBasicLocalTransform();
    void reserve(s32 capacity);
};
}

extern "C" s32 func_0023D528(Animator::NodeSet *set, const Name *name);

/* Adds a joint with its local matrix unless the set already has one with that name. */
extern "C" void func_0023D5AC(Animator::NodeSet *set, const Name *name, const Name *parentName, const Matrix *local)
{
    if (func_0023D528(set, name) >= 0) {
        return;
    }
    set->createBasicLocalTransform();
    s32 parent = func_0023D528(set, parentName);
    set->reserve(set->count + 1);
    set->joints[set->count] = Joint(*name, parent);
    set->locals[set->count] = *local;
    set->count++;
}
