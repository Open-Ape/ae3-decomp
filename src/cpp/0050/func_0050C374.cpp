#include "common.h"

struct Iter;
struct Str;
extern "C" {
void *func_00252E1C(void) throw();
void func_0016842C(char *, char *, void *) throw();
void func_0024DA28(Iter *it) throw();
s32 func_00252BC4(void *mgr, Iter *it, const char *name, void *pat) throw();
s32 func_0024DBAC(Iter *it) throw();
void func_0024DAC0(Iter *it) throw();
s32 func_0024DC68(Iter *it) throw();
s32 func_0024DC54(Iter *it) throw();
void func_0026DD4C(Str *s, s32 v) throw();
s32 func_0026DF50(Str *s) throw();
void func_0026DDC8(Str *s) throw();
extern u8 D_006EB780[];
}

/* iterator over the entries matching a pattern; constructed and destroyed around the loop */
struct Iter {
    u8 pad[0x10];
    Iter() { func_0024DA28(this); }
    ~Iter() { func_0024DAC0(this); }
    s32 done() { return func_0024DBAC(this); }
    s32 get() { return func_0024DC68(this); }
    void next() { func_0024DC54(this); }
};
/* plain buffer, set up and released by hand inside the loop */
struct Str {
    u8 pad[0x10];
    void init(s32 v) { func_0026DD4C(this, v); }
    void use() { func_0026DF50(this); }
    void release() { func_0026DDC8(this); }
};

struct Obj {
    s32 state;
    u8 pad04[0x50 - 0x04];
    char name[0x40];
    void *res;
};

extern "C" void func_0050C374(Obj *o)
{
    Str s;

    if (o->res != 0) {
        func_0016842C(o->name, o->name, o->res);
    }
    Iter it;
    func_00252BC4(func_00252E1C(), &it, o->name, D_006EB780);
    for (; !it.done(); it.next()) {
        s.init(it.get());
        s.use();
        s.release();
    }
    o->state = 3;
}
