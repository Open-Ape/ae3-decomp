#include "common.h"

void operator delete(void *) throw();

/* Layout inferred from the vector release and deque iterator copies. */
struct Item {
    virtual ~Item() throw();
};
struct It {
    s32 *cur, *first, *last, **node;
};

extern "C" {
void deque_copyIterator_Octaword(It *, const It *) throw();
void deque_destroyRange_Octaword(It *, It *, s32) throw();
void deque_destruct_base_Octaword(void *) throw();
void vector_free_EntityState(s32 *, s32) throw();
}

struct Vec {
    s32 *start, *finish, *cap;
    /* matching device: pass the beginning and count together to the allocator. */
    static void Release(s32 *p, s32 n) throw() { vector_free_EntityState(p, n); }
    ~Vec() throw() { Release(start, cap - start); }
};
struct Deque {
    s32 map[2];
    It start, finish;
};
struct EntityStateMachine {
    u8 pad[8];
    Vec list;
    Item *item;
    Deque queue;
};

/* matching device: inline the common cleanup at both destructor entries. */
static inline void Destroy(EntityStateMachine *self)
{
    Deque *q = &self->queue;
    delete self->item;
    It a, b, c, d;
    a.cur = self->queue.start.cur;
    a.first = self->queue.start.first;
    a.last = self->queue.start.last;
    a.node = self->queue.start.node;

    deque_copyIterator_Octaword(&b, &self->queue.finish);
    deque_copyIterator_Octaword(&c, &a);
    deque_copyIterator_Octaword(&d, &b);
    deque_destroyRange_Octaword(&c, &d, 0);
    deque_destruct_base_Octaword(q);
    self->list.~Vec();
}

/* Copy of the destructor for derived classes: deletes the current state, the names of past states and the list of old
 * states. */
extern "C" void EntityStateMachine_destruct_base(EntityStateMachine *self)
{
    Destroy(self);
}

/* Deletes the current state, the names of the past states and the list of old states when the object of the machine
 * goes away. */
extern "C" void EntityStateMachine_destruct(EntityStateMachine *self)
{
    Destroy(self);
}
