// textFiles_addCommon: opens "/static" ("bin") through the archive manager, reads the data and size of "common_txt"
// (key built as a COW std::string) and loads them as "monitor" (mode 2), then parses "monitor" into a temporary
// deque owner. The three callees whose results are unused must be void: a call returning a value resets the
// scheduler's dependence chain on v0 and moves `li a3,2` ahead of `move a1,v0`.
#include "common.h"

struct Iter;
struct Owner;
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));

extern "C" {
void *fileReader(void) throw();
void FileList_construct(Iter *it) throw();
void FileList_destruct(Iter *it) throw();
s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, void *pat) throw();
s32 FileList_findData(Iter *it, const char *key) throw();
s32 FileList_findSize(Iter *it, const char *key) throw();
void text_addFile(s32 a, s32 b, void *blk, s32 n) throw();
void TextKeyList_construct(Owner *o) throw();
void TextKeyList_walk(Owner *o) throw();
void TextKeyList_destruct(Owner *o) throw();
void text_listKeys(void *blk, Owner *o) throw();
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
extern char D_0072BFB4;
extern char D_006DBC18[];
extern u8 D_006DBC10[];
extern char D_006DBC20[];
extern u8 D_006DBC30[];
}

struct Iter {
    s32 pad;
    Iter() { FileList_construct(this); }
    ~Iter() { FileList_destruct(this); }
};

struct Owner {
    void *d;
    Owner() { TextKeyList_construct(this); }
    ~Owner() { TextKeyList_destruct(this); }
};

static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->len] = D_0072BFB4; return s->p; }
static inline void destroy(String *s, Alloc *a)
{
    string_Rep_M_dispose((Rep *)s->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

extern "C" void textFiles_addCommon(void)
{
    void *mgr = fileReader();
    Iter it;
    FileReader_listDirectory(mgr, &it, D_006DBC18, D_006DBC10);
    String s;
    Alloc a;
    string_constructWithCString(&s, D_006DBC20, &a);
    s32 x = FileList_findData(&it, c_str(&s));
    s32 y = FileList_findSize(&it, c_str(&s));
    text_addFile(x, y, D_006DBC30, 2);
    {
        Owner o;
        text_listKeys(D_006DBC30, &o);
        TextKeyList_walk(&o);
    }
    destroy(&s, &a);
}
