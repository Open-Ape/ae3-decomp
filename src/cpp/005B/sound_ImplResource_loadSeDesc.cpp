#include "common.h"
extern "C" {

typedef struct { s32 w[4]; } Obj16;
typedef struct { char *data; s32 pad[3]; } Str;
typedef struct { s32 a; s32 i; s32 pad[2]; } List;
typedef struct { char *name; s32 pad; s32 a8; s32 aC; } Entry;

extern s32 fileReader(void);
extern s32 FileReader_getDefaultAllocator(s32);
extern s32 FileReader_load(s32, void *, s32, s32);
extern void PackageReader_construct(Obj16 *, s32);
extern s32 string_constructCopy(Str *, void *);
extern s32 strlen(const char *);
extern s32 string_appendCharsN(Str *, const char *, s32);
extern s32 PackageSection_construct(List *);
extern void PackageReader_getSection(Obj16 *, void *, List *);
extern s32 PackageSection_getCount(List *);
extern Entry *PackageSection_getEntry(List *, s32);
extern s32 strcmp(const char *, const char *);
extern void *operator_new(s32);
extern s32 exdb_getNewDeleteAllocator(void);
extern s32 ExdbSeDesc_constructWithAllocator(void *, s32, s32, s32);
extern s32 ExdbSeDesc_construct(void *, s32, s32);
extern s32 PackageSection_destruct(List *);
extern s32 string_Rep_M_dispose(void *, Obj16 *);
extern s32 allocator_destruct_Char(Obj16 *);
extern s32 allocator_destruct_base_Char(Str *);
extern s32 PackageReader_destruct(Obj16 *);
extern char D_00713CC8[];
extern char D_00713CE0[];
extern char D_00713CE8[];
extern u8 D_0072BFB4;


}
static inline bool done(const List &l, s32 n) { return l.i >= n; }
/* Loads the table with the descriptions of the sound effects of this set; called by the constructor. */
extern "C" void sound_ImplResource_loadSeDesc(u8 *self)
{
    Obj16 a;
    Str s;
    List list;
    Obj16 tmp;
    s32 r;
    s32 t;
    s32 n;
    void *p;
    Entry *e1;
    Entry *e2;
    void *p2;
    Entry *e3;
    Entry *e4;

    r = fileReader();
    t = FileReader_load(r, D_00713CC8, FileReader_getDefaultAllocator(r), 0);
    PackageReader_construct(&a, t);
    string_constructCopy(&s, self);
    string_appendCharsN(&s, D_00713CE0, strlen(D_00713CE0));
    {char *nm = D_00713CE8;
    PackageSection_construct(&list);
    list.i = 0;
    PackageReader_getSection(&a, nm, &list);}
    for (; !done(list, PackageSection_getCount(&list)); list.i++) {
        {
        Entry *e = PackageSection_getEntry(&list, list.i);
        s.data[*(s32 *)(s.data - 0xC)] = D_0072BFB4;
        if (strcmp(e->name, s.data) == 0) {
            if (self[0x58]) {
                p = operator_new(4);
                e1 = PackageSection_getEntry(&list, list.i);
                e2 = PackageSection_getEntry(&list, list.i);
                ExdbSeDesc_constructWithAllocator(p, e1->a8, e2->aC, exdb_getNewDeleteAllocator());
                *(void **)(self + 0x10) = p;
            } else {
                p2 = operator_new(4);
                e3 = PackageSection_getEntry(&list, list.i);
                e4 = PackageSection_getEntry(&list, list.i);
                ExdbSeDesc_construct(p2, e3->a8, e4->aC);
                *(void **)(self + 0x10) = p2;
            }
            break;
        }
        }
    }
    PackageSection_destruct(&list);
    string_Rep_M_dispose(s.data - 0xC, &tmp);
    allocator_destruct_Char(&tmp);
    allocator_destruct_base_Char(&s);
    PackageReader_destruct(&a);
}
