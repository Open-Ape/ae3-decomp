#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern const Name D_00714EB0, D_00714ED0, D_00714EF0, D_00714F10, D_00714F30;
extern char D_00714F50[];
extern const char D_0072BFB4;
s32 std_throw_out_of_range(const char *) throw();
Name Octaword_fromText(const char *s) throw();
}

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct Str;
extern "C" {
void string_constructWithCString(Str *s, const char *str, const Alloc *a) throw();
void string_constructCopy(Str *a, const Str *b) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(Str *s) throw();
}
static inline void assign(char &c1, const char &c2) { c1 = c2; }
struct Str {
    char *p;
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    Str(const Str &o) { string_constructCopy(this, &o); }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const { u32 n = size(); assign(p[n], D_0072BFB4); return p; }
    ~Str()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
};

extern "C" void vector_destroyPointers_String(Str *a, Str *b, s32 c) throw();
extern "C" void StringVector_free(Str *a, s32 n) throw();

struct Vec {
    Str *start, *finish, *eos;
    int size() const { return finish - start; }
    Str &operator[](int n) { return start[n]; }
    ~Vec() { vector_destroyPointers_String(start, finish, 0); StringVector_free(start, eos - start); }
};

extern "C" Vec text_split(Str s, s32 c) throw();

struct Info { u8 pad[0x60]; char name[1]; };
struct Mgr;
extern "C" {
extern Mgr *D_006B3EB0;
extern s32 D_00697F10;
void *operator_new(s32) throw();
void Sound_construct(Mgr *) throw();
void Sound_createState(Mgr *) throw();
void *Sound_getBgmTable(Mgr *) throw();
Info *ExdbBgmDesc_findRow(void *, const Name &) throw();
}

/* Returns the file name, without its ending, of one of the four songs for the genie's dance; any other number gives
 * the first song. */
extern "C" Name genieSongs_getFileName(s32 kind)
{
    Name n;
    if (kind == 0) n = D_00714EB0;
    else if (kind == 1) n = D_00714ED0;
    else if (kind == 2) n = D_00714EF0;
    else if (kind == 3) n = D_00714F10;
    else n = D_00714F30;
    if (D_006B3EB0 == 0) {
        Mgr *m = (Mgr *)operator_new(0x34);
        Sound_construct(m);
        D_006B3EB0 = m;
    }
    if (D_00697F10 == 0)
        Sound_createState(D_006B3EB0);
    Str s(ExdbBgmDesc_findRow(Sound_getBgmTable(D_006B3EB0), n)->name);
    Vec v = text_split(s, '.');
    if (v.size() == 0)
        std_throw_out_of_range(D_00714F50);
    return Octaword_fromText(v[0].c_str());
}
