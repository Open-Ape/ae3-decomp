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
void func_004C8C08(It *, const It *) throw();
void func_004C8C80(It *, It *, s32) throw();
void func_004C742C(void *) throw();
void func_005E4F94(s32 *, s32) throw();
}

struct Vec {
    s32 *start, *finish, *cap;
    /* matching device: pass the beginning and count together to the allocator. */
    static void Release(s32 *p, s32 n) throw() { func_005E4F94(p, n); }
    ~Vec() throw() { Release(start, cap - start); }
};
struct Deque {
    s32 map[2];
    It start, finish;
};
struct B_003783A8 {
    u8 pad[8];
    Vec list;
    Item *item;
    Deque queue;
};

/* matching device: inline the common cleanup at both destructor entries. */
static inline void Destroy(B_003783A8 *self)
{
    Deque *q = &self->queue;
    delete self->item;
    It a, b, c, d;
    a.cur = self->queue.start.cur;
    a.first = self->queue.start.first;
    a.last = self->queue.start.last;
    a.node = self->queue.start.node;

    func_004C8C08(&b, &self->queue.finish);
    func_004C8C08(&c, &a);
    func_004C8C08(&d, &b);
    func_004C8C80(&c, &d, 0);
    func_004C742C(q);
    self->list.~Vec();
}

extern "C" void func_003783A8(B_003783A8 *self)
{
    Destroy(self);
}

extern "C" void func_00378484(B_003783A8 *self)
{
    Destroy(self);
}
