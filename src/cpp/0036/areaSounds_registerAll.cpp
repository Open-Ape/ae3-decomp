#include "common.h"

// Builds one object per entry of a list and registers it in a std::map<std::string, Obj *> (GCC 3.2 libstdc++
// COW std::string shapes): map[name] = new Obj(name, D_00697F4C + entry->off, sound_getAreaHdBuffer()).
// string_constructWithCString = string(const char *, const allocator &), string_assign = string::assign(const string &),
// string_Rep_M_dispose = _Rep::_M_dispose, allocator_destruct_Char = ~allocator, allocator_destruct_base_Char = ~_Alloc_hider,
// map_get_SoundResourceSlot = map::operator[], operator_new = operator new. Placeholder names.
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; char *refdata() { return (char *)(this + 1); } char *refcopy() { ref++; return refdata(); } };

extern "C" {
extern Rep D_00772900;
void string_constructWithCString(void *s, const char *str, const Alloc *a) throw();
void *string_assign(void *a, const void *b) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(void *s) throw();
void *operator_new(u32 n) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String() { Alloc a; string_Rep_M_dispose((Rep *)p - 1, &a); allocator_destruct_Char(&a); allocator_destruct_base_Char(this); }
} __attribute__((aligned(16)));

struct MStr {
    char *p;
    MStr() { Alloc a; p = D_00772900.refcopy(); allocator_destruct_Char(&a); }
    MStr &operator=(const String &o) { string_assign(this, &o); return *this; }
};

struct Entry { char name[0x20]; s32 off; };
struct Obj {
    MStr name;
    s32 f4;
    char *f8;
    s32 fC;
    bool f10;
    Obj(const String &n, char *p, s32 c) : f4(0), f8(p), fC(c), f10(false) { name = n; }
};
inline void *operator new(u32 n) { return operator_new(n); }

struct Map { s32 dummy; };
struct List;

extern "C" {
extern Map D_00744D28;
extern List D_00714968;
extern char *D_00697F4C;
Obj *&map_get_SoundResourceSlot(Map *m, const String &k) throw();
s32 Exdbarea_se_table_getTypeName(void) throw();
List *configPool_findTable(List *l, s32 v) throw();
s32 Exdbarea_se_table_getRowCount(List *l) throw();
Entry *Exdbarea_se_table_getRow(List *l, s32 i) throw();
s32 sound_getAreaHdBuffer(void) throw();
}

/* Makes an entry for each area with sound effects of its own, at the offset in sound memory that the table names. */
extern "C" void areaSounds_registerAll(void)
{
    s32 i;
    List *l = configPool_findTable(&D_00714968, Exdbarea_se_table_getTypeName());
    for (i = 0; i < Exdbarea_se_table_getRowCount(l);) {
        Entry *e = Exdbarea_se_table_getRow(l, i++);
        if (e) {
            map_get_SoundResourceSlot(&D_00744D28, String(e->name)) =
                new Obj(String(e->name), D_00697F4C + e->off, sound_getAreaHdBuffer());
        }
    }
}
