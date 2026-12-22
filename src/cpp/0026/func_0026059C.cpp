#include "common.h"

/* Finds the value of a parameter track at a given time. Layouts and names are inferred from the accesses. */
struct ParamKey {
    f32 time;
    u128 value;
};

/* The iterator of a standard vector. `!=` is the negated `==`, which keeps the loop's end test as retail has it. */
struct KeyIterator {
    ParamKey *key;
    explicit KeyIterator(ParamKey *const &k) : key(k) {}
    KeyIterator &operator++()
    {
        ++key;
        return *this;
    }
    ParamKey &operator*() const { return *key; }
    ParamKey *operator->() const { return key; }
    ParamKey *const &base() const { return key; }
};
inline bool operator==(const KeyIterator &a, const KeyIterator &b) { return a.base() == b.base(); }
inline bool operator!=(const KeyIterator &a, const KeyIterator &b) { return !(a == b); }

struct ParamTrack {
    s32 pad;
    ParamKey *start;
    ParamKey *finish;
    KeyIterator begin() { return KeyIterator(start); }
    KeyIterator end() { return KeyIterator(finish); }
};

extern "C" {
void func_0025FD38(ParamKey *, const ParamKey *, const ParamKey *, f32);
s32 func_0026059C(ParamTrack *, ParamKey *, f32);
}

s32 func_0026059C(ParamTrack *track, ParamKey *out, f32 time)
{
    if (track->start == track->finish)
        return 0;
    if (time <= track->start->time) {
        *out = *track->start;
        return 1;
    }
    ParamKey *last = track->finish - 1;
    if (last->time <= time) {
        *out = *last;
        return 1;
    }
    KeyIterator key = track->begin();
    KeyIterator previous = key;
    while (++key != track->end()) {
        if (time <= key->time) {
            func_0025FD38(out, &*previous, &*key, time);
            return 1;
        }
        previous = key;
    }
    return 0;
}

struct Name {
    u128 a, b;
};

struct NodeBase {
    NodeBase *next, *previous;
};

struct Node;

struct Keys {
    s32 pad;
    void *start, *finish, *limit;
};

/* The object that owns the tracks. func_00260700 is another constructor of the same class. */
struct Animator {
    Name name;
    Name parent;
    Keys keys40;
    s32 mode;
    s32 pad54;
    Keys keys58;
    s32 pad68[2];
    Name target;
    Keys keys90;
    Node *events;
    bool flagA4, flagA5, flagA6;
    s16 idA8, idAA;
    bool flagsAC[8];
    s32 unkB4;
};

extern "C" {
NodeBase *func_0044E420(u32);
void func_00260638(Animator *, const Name *, const Name *, const Name *, s32);
}

void func_00260638(Animator *self, const Name *name, const Name *parent, const Name *target, s32 mode)
{
    /* matching device: an unused local keeps retail's 16 spare bytes of stack (an allocator temporary). */
    u8 allocator[16];

    self->name = *name;
    self->parent = *parent;
    self->keys40.start = 0;
    self->keys40.finish = 0;
    self->keys40.limit = 0;
    self->mode = mode;
    self->keys58.start = 0;
    self->keys58.finish = 0;
    self->keys58.limit = 0;
    self->target = *target;
    self->keys90.start = 0;
    self->keys90.finish = 0;
    self->keys90.limit = 0;

    NodeBase *node = func_0044E420(sizeof(NodeBase) + 8);
    self->events = (Node *)node;
    node->next = node;
    node->previous = node;

    self->flagA4 = false;
    self->flagA5 = false;
    self->flagA6 = false;
    self->idA8 = -1;
    self->idAA = -1;
    self->flagsAC[0] = false;
    self->flagsAC[1] = false;
    self->flagsAC[2] = false;
    self->flagsAC[3] = false;
    self->flagsAC[4] = false;
    self->flagsAC[5] = false;
    self->flagsAC[6] = false;
    self->flagsAC[7] = false;
    self->unkB4 = 0;
}
