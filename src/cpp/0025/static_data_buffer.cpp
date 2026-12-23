// The constructor of the class that owns a StaticDataBufferImpl. The constructor of the latter,
// StaticDataBufferImpl::StaticDataBufferImpl(const char*, int, const char*, const char*) (name from the game's own
// debug text at 0x006EB788), is built into it. The name StaticDataBuffer is inferred from that. Both copies of the
// constructor and of the destructor come from here. Member names are guesses.
//
// A static data buffer holds one file at a time: the data of the player, of a costume or of the RC car.
#include "common.h"

/* Hands out the memory of the buffer to the function that reads the file (placeholder class names). */
struct B_0024D358 {
    s32 unknown04;
    virtual void key();
    virtual ~B_0024D358();
};
struct C_006AF368 : B_0024D358 {
    u8 *start, *next, *last;
    s32 size;
    virtual void key();
    virtual ~C_006AF368();
};

extern "C" {
/* "StaticDataBufferImpl::StaticDataBufferImpl(const char*, int, const char*, const char*)" */
extern const char D_006EB788[];
void *func_0036EDAC(u32 size, const char *name, const char *function) throw();
}

struct StaticDataBufferImpl {
    s32 state; /* 0: empty, 1: the file is wanted at once, 2: it is read in the background, 3: it is in use */
    u8 *data;
    C_006AF368 allocator;
    const char *directory;
    u8 pad24[0xC];
    s128 fileName[2];
    char path[64]; /* of the file: the directory and its name */
    const char *effects; /* the group of effects that the file belongs to, or null */

    StaticDataBufferImpl(const char *name, int size, const char *directory, const char *effects)
        : state(0), data((u8 *)func_0036EDAC(size, name, D_006EB788))
    {
        allocator.unknown04 = 0;
        allocator.start = data;
        allocator.next = data;
        allocator.last = 0;
        allocator.size = size;
        this->directory = directory;
        this->effects = effects;
    }
    ~StaticDataBufferImpl() throw(); /* func_0050C2F4 */
};

class StaticDataBuffer {
public:
    StaticDataBuffer(const char *name, int size, const char *directory, const char *effects);
    ~StaticDataBuffer();

    StaticDataBufferImpl *impl;
};

StaticDataBuffer::StaticDataBuffer(const char *name, int size, const char *directory, const char *effects)
    : impl(new StaticDataBufferImpl(name, size, directory, effects))
{
}

StaticDataBuffer::~StaticDataBuffer() { delete impl; }
