/*
 * The constructor of the collision detector. Both copies of it come from here.
 * matching device: -finline-limit=400 decides which calls of std::max are built in, and -fforce-addr orders the addresses of
 * its arguments.
 */
#include <algorithm>
#include "game/collision/collision_detector.h"

extern "C" {
void *MemoryManager_allocate(u32 size, const char *name, const char *function);  /* memory with a name */
void MemoryManager_free(void *memory);
}

struct NewTree : AABBTree {
    NewTree() { AABBTree_construct(this); }
    void resize(u32 size) { AABBTree_resize(this, size); }
};

/* CollisionDetectorImpl with its constructor, which only this file needs. */
struct NewDetector {
    void *first, *last;
    u32 capacity;
    NewTree tree;

    NewDetector(u32 size) : first(0), last(0) { resize(size); }

    /* Makes room for this number of shapes of any kind. The function is named in the text that the memory manager gets. */
    void resize(u32 size)
    {
        MemoryManager_free(first);
        u32 bytes = std::max(std::max(std::max(sizeof(SpherePrim), sizeof(BoxPrim)), sizeof(MeshPrim)), sizeof(CylinderPrim));
        first = MemoryManager_allocate(bytes * size, "CollisionPrim", "void CollisionDetectorImpl::resize(unsigned int)");
        last = first;
        capacity = size;
        tree.resize(size * 2);
    }
};

CollisionDetector::CollisionDetector(u32 capacity) : impl((CollisionDetectorImpl *)new NewDetector(capacity)) {}
