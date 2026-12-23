// PlatformEntity_destruct (D2/D1), PlatformEntity_delete (D0).
#include "game/entity/PlatformEntity.h"

struct Name { s128 a, b; };
struct Iterator { int *cur, *first, *last, **node; };
struct Deque {
    int **map;
    unsigned int capacity;
    Iterator begin, end;
};
struct Object {
    virtual ~Object() throw();
    virtual void slot2();
    virtual void release() throw();
};
struct Holder {
    Object *p;
    ~Holder() { delete p; }
};

extern "C" {
extern Name D_0071AD20;
extern char Entity_vtable[], PlatformEntity_vtable[];
void func_00383170(void *) throw();
void func_00385258(void *) throw();
void ***func_00281870() throw();
s32 func_0028197C(void ***, const Name &) throw();
void func_002801EC(s32, s32) throw();
void func_005F6B38(Iterator *, const Iterator *) throw();
void func_005F6BA8(Iterator *, Iterator *, int) throw();
void func_005F6AE4(Deque *) throw();
void func_0025E9EC(void *) throw();
void func_0037D6B8(void *) throw();
void func_00381320(void *) throw();
void func_005F2818(void *) throw();
}

/* matching device: inline cleanup into both destructor variants for the stack layout. */
static inline void cleanup(PlatformEntity *self, bool deleting) throw() __attribute__((always_inline));
static inline void cleanup(PlatformEntity *self, bool deleting) throw()
{
    *(void **)self = PlatformEntity_vtable;
    if (self->snap) {
        void *old = self->snap;
        func_00383170(old);
        ::operator delete(old);
        self->snap = 0;
    }
    delete (Object *)self->soundHolder;
    if (self->shapes) {
        void *old = self->shapes;
        func_00385258(old);
        ::operator delete(old);
    }
    if (self->plugin)
        ((Object *)self->plugin)->release();
    void ***context = func_00281870();
    Name name = D_0071AD20;
    func_002801EC(func_0028197C(context, name), (s32)self->model);
    if (self->settings.listener)
        ((Object *)self->settings.listener)->release();
    delete (Holder *)self->pathMotion;
    Deque *q = (Deque *)&self->history;
    Iterator first;
    /* matching device: the beginning cursor is carried in t5. */
    register int *cursor asm("t5") = (int *)self->history.begin.cur;
    /* matching device: keep the lower block bound in t4. */
    register int *lower asm("t4") = (int *)self->history.begin.first;
    /* matching device: keep the upper block bound in t7. */
    register int *upper asm("t7");
    /* matching device: retain the deque node pointer in t6. */
    register int **node asm("t6");
    /* matching device: the deleting destructor reads the node before the upper bound. */
    if (deleting) {
        node = (int **)self->history.begin.node;
        upper = (int *)self->history.begin.last;
    } else {
        upper = (int *)self->history.begin.last;
        node = (int **)self->history.begin.node;
    }
    /* matching device: keep all four words live through the iterator copy. */
    __asm__("" : "+r"(cursor), "+r"(lower), "+r"(upper), "+r"(node));
    first.cur = cursor;
    first.first = lower;
    first.last = upper;
    first.node = node;
    Iterator last, a, b;
    func_005F6B38(&last, (Iterator *)&self->history.end);
    {
        /* matching device: keep the a0 argument live during call setup. */
        register __typeof__(&a) arg asm("a0") = &a;
        /* matching device: preserve the address through call setup. */
        __asm__("" : "+r"(arg));
        func_005F6B38(arg, &first);
    }
    func_005F6B38(&b, &last);
    func_005F6BA8(&a, &b, 0);
    func_005F6AE4(q);
    func_0025E9EC(self->motionEvents);
    func_0037D6B8(self->messages);
    func_00381320(self->mover);
    func_005F2818(&self->trigger);
    *(void **)self = Entity_vtable;
}

extern "C" void PlatformEntity_destruct(PlatformEntity *self)
{
    cleanup(self, false);
}

extern "C" void PlatformEntity_delete(PlatformEntity *self)
{
    cleanup(self, true);
    ::operator delete(self);
    /* matching device: the deleting destructor returns after operator delete. */
    __asm__ volatile("");
}
