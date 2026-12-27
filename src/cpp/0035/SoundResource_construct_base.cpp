// SoundResource_construct_base: *out = new Item(std::string(name), a, b, c, d) (0x60-byte object; COW std::string temporary).
typedef unsigned int size_t;
typedef unsigned char u8;
typedef int s32;

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));
struct Item;

extern "C" {
void *_Znwj(size_t);
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_Rep_M_destroy(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
void sound_ImplResource_construct(Item *it, const String *name, s32 a, s32 b, u8 c, u8 d) throw();
}

static inline void destroy(String *s, Alloc *a)
{
    char *data = s->p;
    int *count = (int *)data - 1;
    int refs = *count;
    *count = refs - 1;
    if (refs <= 0)
        string_Rep_M_destroy((Rep *)data - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

struct Holder { Item *item; };

extern "C" void SoundResource_construct_base(Holder *h, const char *name, s32 a, s32 b, u8 c, u8 d)
{
    String s;
    Alloc al;
    Alloc al2;
    Item *it = (Item *)_Znwj(0x60);
    string_constructWithCString(&s, name, &al);
    sound_ImplResource_construct(it, &s, a, b, c, d);
    h->item = it;
    destroy(&s, &al2);
}
