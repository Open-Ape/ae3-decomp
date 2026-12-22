// func_0024DF30: card/file task step, opens "<prefix><name>" through the static manager then polls it.
typedef unsigned char u8;
typedef signed char s8;

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { int length; int capacity; int refcount; };
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void func_00627128(String *s, const char *str, Alloc *a);
void func_00627550(String *s, const String *o);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C70(Alloc *a);
void func_00626C68(String *s);
int func_00252924(String *s);
extern char D_0072BFB4;
extern const char D_006493C8[];
}
static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->length] = D_0072BFB4; return s->p; }
static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

struct Mgr { char pad; };
extern "C" {
void func_0049A688(Mgr *m);
extern s8 D_0072C7A0;
extern Mgr D_00771798;
int func_001DA940(Mgr *m, int *id, const char *path, int *out);
int func_001DA880(Mgr *m, int id, int mode, int z);
int func_001DB6A4(Mgr *m, int id, int *res);
int func_001DB798(Mgr *m, int id);
int func_00435D60(int);
}
static inline Mgr *GetMgr()
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        *(volatile s8 *)&D_0072C7A0 = 1;
    }
    return &D_00771798;
}

struct RawStr { char *p; };
struct Task {
    RawStr name;
    int pad4;
    int f8;
    int padC[2];
    int id;      // 0x14
    int state;   // 0x18
    int f1C;
    int pad20;
    int f24;
    int pad28[13];
    int result;  // 0x5C
};

#ifdef VERSION_SCPS_15096
extern "C" void func_0049BF08(String *sum, const String *a, const String *b);
#endif
extern "C" int func_0024DF30(Task *t, u8 mode)
{
    Mgr *m = GetMgr();
    int st = t->state;
    if ((unsigned)(st - 4) < 2) return 0;
    if (st == 2) return 0;
    if (st == 0) {
#ifdef VERSION_SCPS_15096
        String path;
        String prefix;
        Alloc a;
        func_00627128(&prefix, D_006493C8, &a);
        func_0049BF08(&path, &prefix, (String *)&t->name);
        int opened = func_001DA940(m, &t->id, c_str(&path), &t->f1C);
        Alloc b;
        destroy(&path, &b);
        destroy(&prefix, &b);
        if (!opened) {
            t->state = 5;
            return 0;
        }
        t->state = 1;
#else
        String s;
        Alloc a;
        func_00627128(&s, D_006493C8, &a);
        func_00627550(&s, (String *)&t->name);
        func_00252924(&s);
        if (func_001DA940(m, &t->id, c_str(&s), &t->f1C) == 0) {
            t->state = 5;
            destroy(&s, &a);
            return 0;
        }
        t->state = 1;
        destroy(&s, &a);
#endif
    }
    int r = func_001DA880(m, t->id, mode, 0);
    if (r == 1) {
        int res __attribute__((aligned(16)));
        func_001DB6A4(m, t->id, &res);
        func_001DB798(m, t->id);
        if (res < 0) {
            t->result = res;
            t->state = 5;
            return 0;
        }
        switch (t->state) {
        case 1:
            t->state = 2;
            t->f8 = t->f24;
            return 1;
        case 3:
            t->result = res;
            t->state = 4;
            func_00435D60(0);
            return 1;
        }
    }
    return 1;
}
