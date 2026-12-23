// scan one directory level: builds the full path, lists it, enters it and visits every sub-directory entry.
#include "common.h"

extern "C" u32 strlen(const char *) throw();

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; char *refcopy() { ref++; return (char *)(this + 1); } };
struct String { char *p; } __attribute__((aligned(16)));

struct Entry { u32 flags; s32 pad[15]; };

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
};
typedef __normal_iterator<Entry *, Entry &> iterator;

struct EVec {
    Entry *_M_start;
    Entry *_M_finish;
    Entry *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    Entry &operator[](u32 n) { return *(begin() + n); }
};

struct Dir {
    s32 pad0;
    char **names;   /* 0x04 */
    EVec entries;   /* 0x08 */
    s32 count;      /* 0x14 */
    s32 pad18[2];
};

struct Scanner;

extern "C" {
extern Rep D_00772900;
extern char D_0072BFB4;
extern const char D_006EB1D8[];
void func_00626C70(Alloc *a);
void func_00626D48(Rep *r, Alloc *a);
void func_00626C68(String *s);
void func_00626FB0(String *s, const String *o);
String *func_00627248(String *s, const char *str, u32 n);
void func_00627600(String *s, const char *str, u32 n);
String *func_00627718(String *s, const String *o);
void func_0024DCF8(Dir *d);
void func_0024DD6C(Dir *d, String *path);
void func_0024DD54(Dir *d);
s32 func_002520F8(Scanner *o, s32 v);
s32 func_0024FA04(Scanner *o, s32 v);
void *func_0024F9A0(Scanner *o, const char *path);
s32 func_002505F4(Scanner *o, const char *name, s32 a, s32 b);
}

struct Scanner { String name; };

static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->len] = D_0072BFB4; return s->p; }
static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" s32 func_00250D84(Scanner *o, const char *path, s32 arg, s32 nested)
{
    String s;
    Alloc a;
    s32 i;

    if (!nested) {
        func_002520F8(o, 1);
        func_0024FA04(o, 1);
    }
    s.p = D_00772900.refcopy();
    func_00626C70(&a);
    if (path != 0) {
        if (path[0] == '/') {
            func_00627248(&s, path + 1, strlen(path + 1));
        } else {
            String t1;
            String t2;
            func_00626FB0(&t2, &o->name);
            func_00627600(&t2, D_006EB1D8, strlen(D_006EB1D8));
            func_00626FB0(&t1, &t2);
            func_00627600(&t1, path, strlen(path));
            func_00627718(&s, &t1);
            destroy(&t1, &a);
            destroy(&t2, &a);
        }
    } else {
        func_00627718(&s, &o->name);
    }
    Dir dir;
    func_0024DCF8(&dir);
    func_0024DD6C(&dir, &s);
    String cwd;
    func_00626FB0(&cwd, &o->name);
    func_0024F9A0(o, c_str(&s));
    for (i = 0; i < dir.count; i++) {
        if (dir.entries[i].flags & 0x2000) {
            const char *n = dir.names[i];
            func_002505F4(o, n, arg, nested);
        }
    }
    func_0024F9A0(o, c_str(&cwd));
    if (!nested) func_0024FA04(o, 1);
    destroy(&cwd, &a);
    func_0024DD54(&dir);
    destroy(&s, &a);
    return 1;
}
