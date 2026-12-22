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
String &func_00627600(String *s, const char *str, u32 n);
String *func_00627718(String *s, const String *o);
void func_0024DCF8(Dir *d);
int func_0024DD6C(Dir *d, String *path);
void func_0024DD54(Dir *d);
}

struct Scanner { String name; void *target; };
extern "C" {
s32 func_00251BC8(void *);
void func_00627128(String *, const char *, Alloc *);
s32 func_0049BF08(String *, const String *, const String *);
void func_0024E5BC(void *, const char *);
}

static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->len] = D_0072BFB4; return s->p; }
static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" s32 func_00251CC0(Scanner *o,const char *path)
{
    if (!func_00251BC8(o)) return 0;
    String s;
    Alloc a;
    String t1,t2;
    s.p = D_00772900.refcopy();
    func_00626C70(&a);
    if (path != 0) {
        if (path[0] == '/') {
            func_00627248(&s, path + 1, strlen(path + 1));
        } else {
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
    String prefix, separator;
    Alloc temp;
    for (s32 i=0; i<dir.count; ++i) {
        if (dir.entries[i].flags & 0x2000) {
            func_00627128(&separator,D_006EB1D8,&a);
            func_0049BF08(&prefix,&separator,&s);
            func_00626FB0(&t1,&prefix);
            func_00627600(&t1,D_006EB1D8,strlen(D_006EB1D8));
            const char *n=dir.names[i];
            func_00626FB0(&t2,&t1);
            func_00627600(&t2,n,strlen(n));
            func_0024E5BC(o->target,c_str(&t2));
            destroy(&t2,&temp);
            destroy(&t1,&temp);
            destroy(&prefix,&temp);
            destroy(&separator,&temp);
        }
    }
    func_0024DD54(&dir);
    destroy(&s,&temp);
    return 0;
}
