// func_0024E10C: card/file task start, opens "<prefix><name>" through the static manager with the given parameters.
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
#ifdef VERSION_SCPS_15096
int func_001DAC20(Mgr *m, int *id, const char *path, int a, int b, int c);
#else
int func_001DAC20(Mgr *m, int *id, const char *path, int a, int b, int c, int d);
#endif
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
    int f4;
    int f8;
    int fC;
    int f10;
    int id;      // 0x14
    int state;   // 0x18
};

#ifdef VERSION_SCPS_15096
extern "C" void func_0049BF08(String *sum, const String *a, const String *b);
#endif
extern "C" int func_0024E10C(Task *t, int a, int b, int n)
{
    Mgr *m = GetMgr();
    t->f4 = a;
    t->fC = b;
    if (n > 0) {
        t->f10 = n;
    } else {
        t->f10 = t->f8;
    }
    func_00435D60(0);
#ifdef VERSION_SCPS_15096
    String path;
    String prefix;
    Alloc tmp;
    func_00627128(&prefix, D_006493C8, &tmp);
    func_0049BF08(&path, &prefix, (String *)&t->name);
    int opened = func_001DAC20(m, &t->id, c_str(&path), t->f4, t->fC, t->f10);
    Alloc al;
    destroy(&path, &al);
    destroy(&prefix, &al);
    if (!opened) {
        t->state = 5;
        return 0;
    }
    t->state = 3;
#else
    String s;
    Alloc al;
    func_00627128(&s, D_006493C8, &al);
    func_00627550(&s, (String *)&t->name);
    func_00252924(&s);
    if (func_001DAC20(m, &t->id, c_str(&s), t->f4, t->fC, t->f10, 0) == 0) {
        t->state = 5;
        destroy(&s, &al);
        return 0;
    }
    t->state = 3;
    destroy(&s, &al);
#endif
    return 1;
}
