// func_0024DD6C: card/file task step, opens "<prefix><name>" through the static manager into this buffer and
// records the block count that was read.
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
int func_001DAA88(Mgr *m, int *id, const char *path, char *buf, int a, int b);
int func_001DA880(Mgr *m, int id, int mode, int z);
int func_001DB6A4(Mgr *m, int id, int *res);
int func_001DB798(Mgr *m, int id);
}
static inline Mgr *GetMgr()
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        *(volatile s8 *)&D_0072C7A0 = 1;
    }
    return &D_00771798;
}

struct Load {
    u8 *buf;   // 0x00
    u8 *end;   // 0x04
    u8 *cur;   // 0x08
    int id;      // 0x0C
    int res;     // 0x10
    int count;   // 0x14
};

#ifdef VERSION_SCPS_15096
extern "C" void func_0049BF08(String *sum, const String *a, const String *b);
extern "C" int func_0024DD6C(Load *t, const String *name)
{
    Mgr *m = GetMgr();
    String path;
    String prefix;
    Alloc a;
    func_00627128(&prefix, D_006493C8, &a);
    func_0049BF08(&path, &prefix, name);
    int opened = func_001DAA88(m, &t->id, c_str(&path), (char *)t->buf, 0x40, 0x400);
    Alloc b;
    destroy(&path, &b);
    destroy(&prefix, &b);
    if (!opened)
        return 0;
    func_001DA880(m, t->id, 1, 0);
    func_001DB6A4(m, t->id, &t->res);
    func_001DB798(m, t->id);
    if (t->res < 0)
        return 0;
    t->count = t->res;
    t->cur = t->buf;
    t->end = t->buf + t->res * 64;
    return 1;
}
#else
extern "C" int func_0024DD6C(Load *t, const String *name)
{
    Mgr *m = GetMgr();
    String s;
    Alloc a;
    func_00627128(&s, D_006493C8, &a);
    func_00627550(&s, name);
    func_00252924(&s);
    if (func_001DAA88(m, &t->id, c_str(&s), (char *)t->buf, 0x40, 0x400) == 0) {
        destroy(&s, &a);
        return 0;
    }
    func_001DA880(m, t->id, 1, 0);
    func_001DB6A4(m, t->id, &t->res);
    func_001DB798(m, t->id);
    if (t->res < 0) {
        destroy(&s, &a);
        return 0;
    }
    t->count = t->res;
    t->cur = t->buf;
    t->end = t->buf + t->res * 64;
    destroy(&s, &a);
    return 1;
}
#endif
