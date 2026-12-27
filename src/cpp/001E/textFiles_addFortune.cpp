// textFiles_addFortune: opens an archive through the archive manager, runs textFiles_makeFortuneNames to fill a vector of COW
// std::string keys (D_0073A0A8), then for each key passes the data and size found for it, plus the key itself,
// to text_addFile (mode 2).
#include "common.h"

struct Iter;
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));
struct Str { char *p; };
struct StrVec {
    Str *b, *e;
    u32 size() const { return e - b; }
    const Str &operator[](u32 n) const { return b[n]; }
};

extern "C" {
void *fileReader(void) throw();
void FileList_construct(Iter *it) throw();
void FileList_destruct(Iter *it) throw();
s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, void *pat) throw();
void textFiles_makeFortuneNames(void) throw();
s32 FileList_findData(Iter *it, const char *key) throw();
s32 FileList_findSize(Iter *it, const char *key) throw();
void text_addFile(s32 a, s32 b, const char *blk, s32 n) throw();
void string_constructCopy(String *s, const Str *src) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
extern char D_0072BFB4;
extern char D_006DBCE0[];
extern u8 D_006DBC10[];
extern StrVec D_0073A0A8;
}

struct Iter {
    s32 pad;
    Iter() { FileList_construct(this); }
    ~Iter() { FileList_destruct(this); }
};

static inline const char *c_str(String *s) { s->p[((Rep *)s->p - 1)->len] = D_0072BFB4; return s->p; }
static inline void destroy(String *s, Alloc *a)
{
    string_Rep_M_dispose((Rep *)s->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

extern "C" void textFiles_addFortune(void)
{
    u32 i = 0;
    void *mgr = fileReader();
    Iter it;
    FileReader_listDirectory(mgr, &it, D_006DBCE0, D_006DBC10);
    textFiles_makeFortuneNames();
    for (;;) {
        if (i >= D_0073A0A8.size()) return;
        Iter *pit = &it;
        String s;
        string_constructCopy(&s, &D_0073A0A8[i]);
        s32 x = FileList_findData(pit, c_str(&s));
        s32 y = FileList_findSize(pit, c_str(&s));
        text_addFile(x, y, c_str(&s), 2);
        Alloc a;
        destroy(&s, &a);
        i++;
    }
}
