// The constructor of the class that owns a CollisionDetectorImpl. It has void CollisionDetectorImpl::resize(unsigned
// int) (name from the game's own debug text at 0x006EA6A0) built in. The name CollisionDetector is inferred from
// that, the names of the members from the text "CollisionPrim" and from AABBTreeImpl::resize(unsigned int). Both
// copies of the constructor come from here; the compiler builds one more call of std::max into the first one.
/* matching device: -finline-limit=400 decides which calls of std::max are built in, and -fforce-addr orders the
   addresses of its arguments. */
#include <algorithm>
#include "common.h"

extern "C" {
extern const char D_006EA6A0[]; /* "void CollisionDetectorImpl::resize(unsigned int)" */
extern const char D_006EA6D8[]; /* "CollisionPrim" */
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
void func_00239844(void *);
void func_00239960(void *, u32 size);
}

/* A tree of boxes around the primitives. */
struct AABBTree {
    void *impl;

    AABBTree() { func_00239844(this); }
    void resize(unsigned int size) { func_00239960(this, size); }
};

/* The kinds of primitives; only their sizes are known. */
struct Prim30 { u8 data[0x30]; };
struct Prim70 { u8 data[0x70]; };
struct Prim80 { u8 data[0x80]; };
struct Prim40 { u8 data[0x40]; };

struct CollisionDetectorImpl {
    void *prims, *next;
    u32 capacity;
    AABBTree tree;

    CollisionDetectorImpl(unsigned int size) : prims(0), next(0) { resize(size); }

    /* Makes room for a number of primitives of any kind. */
    void resize(unsigned int size)
    {
        func_0036EDE8(prims);
        u32 bytes = std::max(std::max(std::max(sizeof(Prim30), sizeof(Prim70)), sizeof(Prim80)), sizeof(Prim40));
        prims = func_0036EDAC(bytes * size, D_006EA6D8, D_006EA6A0);
        next = prims;
        capacity = size;
        tree.resize(size * 2);
    }
};

class CollisionDetector {
public:
    CollisionDetector(unsigned int size);

private:
    CollisionDetectorImpl *impl;
};

CollisionDetector::CollisionDetector(unsigned int size) : impl(new CollisionDetectorImpl(size)) {}
