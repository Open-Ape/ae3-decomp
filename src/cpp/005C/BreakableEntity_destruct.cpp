// BreakableEntity_destruct (D2/D1), BreakableEntity_delete (D0).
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
};
struct BreakableEntity {
    virtual void key();
    virtual ~BreakableEntity() throw();
    char pad4[0x4BC];
    void *p4C0;
    char pad4C4[0x7C];
    s32 id;
    char pad544[0x7C];
    void *p5C0;
    char pad5C4[0xD8];
    char *begin, *finish, *end;
    char pad6A8[8];
    void *p6B0;
    char pad6B4[0x50];
    Object *p704;
    Deque items;
    char pad730[0x2B0];
    void *p9E0;
    void *p9E4;
    char pad9E8[0x48];
    void *member;
};
extern "C" {
extern Name D_00716350;
extern char D_006A3298[], Entity_vtable[];
void func_003842F8(void *) throw();
void func_00378B88(void *) throw();
void func_00381D38(void *) throw();
void ***func_00281870() throw();
s32 func_0028197C(void ***, const Name &) throw();
void func_002801EC(s32, s32) throw();
void func_005C1B44(Iterator *, const Iterator *) throw();
s32 func_005C1B68(Iterator *, Iterator *, int) throw();
void func_005C1C80(Deque *) throw();
void func_00463258(void *, void *, int) throw();
void func_0046328C(void *, int) throw();
void func_0037D6B8(void *) throw();
void func_005BFBD8(void *) throw();
}

BreakableEntity::~BreakableEntity() throw()
{
    if (p9E4)
        ::operator delete(p9E4);
    if (p9E0) {
        void *p = p9E0;
        func_003842F8(p);
        ::operator delete(p);
    }
    Iterator a = items.begin, b = items.end;
    func_005C1B68(&a, &b, 0);
    delete p704;
    if (p6B0)
        ::operator delete(p6B0);
    if (p5C0) {
        void *p = p5C0;
        func_00378B88(p);
        ::operator delete(p);
    }
    func_002801EC(func_0028197C(func_00281870(), Name(D_00716350)), id);
    if (p4C0) {
        void *p = p4C0;
        func_00378B88(p);
        ::operator delete(p);
    }
    member = D_006A3298;
    func_00381D38((char *)this + 0x9EC);
    Deque *q = &items;
    b = items.begin;
    func_005C1B44(&a, &items.end);
    Iterator c, d;
    func_005C1B44(&c, &b);
    func_005C1B44(&d, &a);
    func_005C1C80(q);
    func_00463258(begin, finish, 0);
    func_0046328C(begin, (end - begin) >> 5);
    func_0037D6B8((char *)this + 0x684);
    func_005BFBD8((char *)this + 0x84);
    *(void **)this = Entity_vtable;
}
