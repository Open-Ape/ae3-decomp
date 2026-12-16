// func_005F6588 (D2/D1), func_005F6760 (D0).
#include "common.h"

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
extern char D_006A2E98[], D_006B5D40[];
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

struct B_005F6588 {
    void *vtable;
    /* matching device: inline cleanup into both destructor variants for the stack layout. */
    inline void cleanup(bool deleting) throw() __attribute__((always_inline));
    char pad4[0xEC];
    Object *pF0;
    char padF4[0x1BC];
    int id;
    char pad2B4[0x100];
    Object *p3B4;
    char pad3B8[0x48];
    Holder *p400;
    char pad404[0x8C];
    void *p490;
    char pad494[0x6C];
    Object *p500;
    char pad504[0x8C];
    Deque items;
    void *p5B8;
};

inline void B_005F6588::cleanup(bool deleting) throw()
{
    vtable = D_006B5D40;
    if (p5B8) {
        void *old = p5B8;
        func_00383170(old);
        ::operator delete(old);
        p5B8 = 0;
    }
    delete p500;
    if (p490) {
        void *old = p490;
        func_00385258(old);
        ::operator delete(old);
    }
    if (p3B4)
        p3B4->release();
    void ***context = func_00281870();
    Name name = D_0071AD20;
    func_002801EC(func_0028197C(context, name), id);
    if (pF0)
        pF0->release();
    delete p400;
    Deque *q = &items;
    Iterator first;
    /* matching device: the beginning cursor is carried in t5. */
    register int *cursor asm("t5") = items.begin.cur;
    /* matching device: keep the lower block bound in t4. */
    register int *lower asm("t4") = items.begin.first;
    /* matching device: keep the upper block bound in t7. */
    register int *upper asm("t7");
    /* matching device: retain the deque node pointer in t6. */
    register int **node asm("t6");
    /* matching device: the deleting destructor reads the node before the upper bound. */
    if (deleting) {
        node = items.begin.node;
        upper = items.begin.last;
    } else {
        upper = items.begin.last;
        node = items.begin.node;
    }
    /* matching device: keep all four words live through the iterator copy. */
    __asm__("" : "+r"(cursor), "+r"(lower), "+r"(upper), "+r"(node));
    first.cur = cursor;
    first.first = lower;
    first.last = upper;
    first.node = node;
    Iterator last, a, b;
    func_005F6B38(&last, &items.end);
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
    func_0025E9EC((char *)this + 0x460);
    func_0037D6B8((char *)this + 0x40C);
    func_00381320((char *)this + 0x380);
    func_005F2818((char *)this + 0x58);
    vtable = D_006A2E98;
}

extern "C" void func_005F6588(B_005F6588 *self)
{
    self->cleanup(false);
}

extern "C" void func_005F6760(B_005F6588 *self)
{
    self->cleanup(true);
    ::operator delete(self);
    /* matching device: the deleting destructor returns after operator delete. */
    __asm__ volatile("");
}
