#include "common.h"
extern "C" {
bool func_0024F294(void *, u8);
void func_00626D48(void *, void *);
void func_00626C70(void *);
void func_0049C148(void *);
void func_0048C270(int *, int);
void func_00626C68(void *);
}
struct Alloc {
    virtual void *get(int, const char *);
    virtual void put(void *);
    int count;
    void release(void *p) { --count; put(p); }
};
inline void cleanup(char *p, char &tmp) {
    func_00626D48(p-12, &tmp);
    func_00626C70(&tmp);
}
struct Record {
    char *name;
};
struct B_0024ECF4 {
    char *name;
    Alloc *alloc;
    u8 pad[16];
    int *start, *end, *cap;
    int x;
    void *a, *b;
    Record *rec;
    void *c;
    ~B_0024ECF4();
};

B_0024ECF4::~B_0024ECF4()
{
    func_0024F294(this, 1);
    alloc->release(c);
    alloc->release(a);
    alloc->release(b);
    char tmp;
    Record *p = rec;
    if (p) {
        cleanup(p->name, tmp);
        func_0049C148(p);
        ::operator delete(p);
    }
    func_0048C270(start, cap - start);
    cleanup(name, tmp);
    func_00626C68(this);
}
