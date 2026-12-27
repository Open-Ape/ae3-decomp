/* This one comes out as in retail only without the options of the big file. */
#include "game/scripts/mot_stream.h"

using simd::Octaword;

/* The text of the allocator for a key: it is the name of its function. */
#define KEY_ALLOCATOR "static T* MotstreamAlloc<T>::allocate(unsigned int) [with T = MotStream::Key]"

/* matching device: a field as a plain variable; the compiler orders loads and stores of those differently. */
#define PLAIN(type, field) (*(type *)(u8 *)&(field))

extern "C" {

void *MemoryManager_allocate(u32 size, const char *what, const char *function);  /* memory of the game's own allocator */
void DemoNodes_insert(GameVector<PoseTrack> *nodes, PoseTrack *place, const PoseTrack *node);
void DemoNode_copy(PoseTrack *to, const PoseTrack *from);
PoseKey *PoseKeys_copyNew(const PoseKey *first, const PoseKey *last, PoseKey *to, s32 unused);
void PoseKeys_construct(PoseKeys *keys, const u8 *allocator);
void PoseKeys_destruct_base(PoseKeys *keys);
void PoseKeys_destroy(PoseKey *first, PoseKey *last, s32 unused);
void PoseKeys_free(PoseKeys *keys, PoseKey *memory, s32 count);

/* Adds a node with this name and memory for four keys. Returns its number. */
s32 DemoActor_addNode(DemoActor *self, const Octaword *name)
{
    struct { PoseTrack node; u8 allocator; } local;
    /* matching device: the registers of the values, and two values each in s0 and s1. */
    register PoseKeys *keys asm("s1") = &local.node.keys;
    DemoActor *actor = self;
    register GameVector<PoseTrack> *nodes asm("s0") = &actor->nodes;
    local.allocator = 0;
    asm("" : "+r"(name));
    u128 low = PLAIN(const u128, name->lo);
    u128 high = PLAIN(const u128, name->hi);
    PLAIN(u128, local.node.name.hi) = high;
    PLAIN(u128, local.node.name.lo) = low;
    PoseKeys_construct(keys, &local.allocator);
    PoseTrack *end = actor->nodes.last;
    if (end != actor->nodes.limit) {
        if (end)
            DemoNode_copy(end, &local.node);
        ++actor->nodes.last;
    } else {
        DemoNodes_insert(nodes, end, &local.node);
    }
    PoseKeys_destroy(local.node.keys.first, local.node.keys.last, 0);
    PoseKeys_destruct_base(keys);
    register PoseTrack *next asm("t7") = actor->nodes.last;
    PoseTrack *node = next - 1;
    PoseKeys *nodeKeys = &next[-1].keys;
    PoseKey *first = node->keys.first;
    if (u32(node->keys.limit - first) < 4) {
        register PoseKey *last asm("s1") = node->keys.last;
        PoseKey *memory = (PoseKey *)MemoryManager_allocate(4 * sizeof(PoseKey), "MotStream", KEY_ALLOCATOR);
        register s32 used asm("s0") = last - first;
        PoseKeys_copyNew(first, last, memory, 0);
        PoseKey *newLast = memory + used;
        PoseKeys_destroy(node->keys.first, node->keys.last, 0);
        PoseKey *old = node->keys.first;
        PoseKeys_free(nodeKeys, old, node->keys.limit - old);
        node->keys.last = newLast;
        node->keys.limit = memory + 4;
        asm("" ::: "memory");
        node->keys.first = memory;
    }
    return actor->nodes.last - actor->nodes.first - 1;
}

}
