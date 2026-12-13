// func_0035ACEC: *out = new Item(std::string(name), a, b, c, d) (0x60-byte object; COW std::string temporary).
typedef unsigned int size_t;
typedef unsigned char u8;
typedef int s32;

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));
struct Item;

extern "C" {
void *_Znwj(size_t);
void func_00627128(String *s, const char *str, Alloc *a) throw();
void func_00627FC0(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
void func_005B5230(Item *it, const String *name, s32 a, s32 b, u8 c, u8 d) throw();
}

static inline void destroy(String *s, Alloc *a)
{
    char *data = s->p;
    int *count = (int *)data - 1;
    int refs = *count;
    *count = refs - 1;
    if (refs <= 0)
        func_00627FC0((Rep *)data - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

struct Holder { Item *item; };

extern "C" void func_0035ACEC(Holder *h, const char *name, s32 a, s32 b, u8 c, u8 d)
{
    String s;
    Alloc al;
    Alloc al2;
    Item *it = (Item *)_Znwj(0x60);
    func_00627128(&s, name, &al);
    func_005B5230(it, &s, a, b, c, d);
    h->item = it;
    destroy(&s, &al2);
}
