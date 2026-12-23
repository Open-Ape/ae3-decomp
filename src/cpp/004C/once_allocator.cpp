// OnceAllocator_construct: <unnamed>::OnceAllocator::OnceAllocator(int) (name from the game's own debug text at
// 0x006DC138), and the destructor of the class, OnceAllocator_destruct. The allocator has one buffer and always
// gives out the same one, for files that are read one after the other. In the game the class is in a nameless
// namespace. The names of the members are inferred.
#include "common.h"

/* The virtual tables are in the game's data. */
#pragma interface

inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

/* Base class of the allocators for files that are read (placeholder name: the address of its destructor). */
struct B_0024D358 {
    s32 unknown04;

    B_0024D358() : unknown04(0) {}
    virtual void *doalloc(int size, const char *name);
    virtual void dofree(void *);
    virtual void *dorealloc(void *, int size);
    virtual s32 available();
    virtual ~B_0024D358();
};

extern "C" {
extern const char D_006DC138[]; /* the name of the constructor */
extern const char D_006DC168[]; /* "ForFontBitmap" */
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
void func_0036EDE8(void *) throw();
}

struct OnceAllocator : B_0024D358 {
    s32 size;
    void *buffer;

#ifdef VERSION_SCPS_15096
    /* The size is fixed here; later versions take it as an argument. */
    OnceAllocator() : size(0x4B000) { buffer = func_0036EDAC(size, D_006DC168, D_006DC138); }
#else
    OnceAllocator(int bytes) : size(bytes) { buffer = func_0036EDAC(size, D_006DC168, D_006DC138); }
#endif
    virtual void *doalloc(int size, const char *name);
    virtual void dofree(void *);
    virtual void *dorealloc(void *, int size);
    virtual s32 available();
    virtual ~OnceAllocator();
};

OnceAllocator::~OnceAllocator() { func_0036EDE8(buffer); }

#ifdef VERSION_SCPS_15096
extern "C" void OnceAllocator_construct(void *place) { new (place) OnceAllocator; }
#else
extern "C" void OnceAllocator_construct(void *place, int size) { new (place) OnceAllocator(size); }
#endif
