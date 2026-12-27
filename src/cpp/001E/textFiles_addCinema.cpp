// textFiles_addCinema: like textFiles_addCommon, opens a file through the archive manager, builds a COW std::string key and
// passes the data and size found for it, plus the key itself, to text_addFile (mode 2).
#include "common.h"

struct Iter;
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
void text_addFile(s32 a, s32 b, const char *blk, s32 n) throw();
void string_constructWithCString(String *s, const char *str, Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
extern char D_0072BFB4;
extern char D_006DBCF0[];
extern u8 D_006DBC10[];
extern char D_006DBD00[];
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

extern "C" void textFiles_addCinema(void)
{
    void *mgr = fileReader();
    Iter it;
    FileReader_listDirectory(mgr, &it, D_006DBCF0, D_006DBC10);
    String s;
    Alloc a;
    string_constructWithCString(&s, D_006DBD00, &a);
    s32 x = FileList_findData(&it, c_str(&s));
    s32 y = FileList_findSize(&it, c_str(&s));
    text_addFile(x, y, c_str(&s), 2);
    destroy(&s, &a);
}
