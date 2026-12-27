// monkeyMap_load: runs a pattern iterator (FileList_construct / FileList_destruct construct and destroy it) over a manager's
// entries, then parses the matched data with a stack MonkeyMapReader parser (XmlParser-derived, vtable MonkeyMapReader_vtable,
// constructor MonkeyMapReader_construct, holding a std::vector of 48-byte elements with an empty destructor).
// The parser's destructor is inlined: vtable store, the vector's empty element-destructor loop (the R5900
// short-loop nops) and free(), then the base destructor XmlReader_destruct_base.
// Written as C: as C++ (-fexceptions) g++ emits CFI labels after the prologue stores, which stop the assembler
// from moving `sd s2` into the first jal's delay slot as retail has it. The 16-byte iterator is a u128 so it is
// given its stack slot after the parser (retail: parser at sp+0, iterator at sp+0x60).
#include "common.h"

typedef struct Iter {
    u128 q;
} Iter;

typedef struct Elem {
    u8 pad[0x30];
} Elem;

typedef struct Vec {
    Elem *start;
    Elem *finish;
    Elem *end_of_storage;
} Vec;

typedef struct Parser {
    void *vt;
    s32 parser;
    u8 pad[0x48];
    Vec v;
} Parser;

extern void *fileReader(void);
extern void FileList_construct(Iter *it);
extern s32 FileReader_listDirectory(void *mgr, Iter *it, const char *name, void *pat);
extern void FileList_destruct(Iter *it);
extern s32 FileList_findData(Iter *it, const char *key);
extern s32 FileList_findSize(Iter *it, const char *key);
extern void MonkeyMapReader_construct(Parser *p);
extern s32 XmlReader_parse(Parser *p, s32 buf, s32 size, s32 mode);
extern void XmlReader_destruct_base(Parser *p);
extern void free(void *);
extern char D_006EBBF0[];
extern u8 D_006EBBE8[];
extern char D_006EBC00[];
extern void *MonkeyMapReader_vtable[];

static inline void destroy(Elem *first, Elem *last)
{
    for (; first != last; ++first)
        ;
}
static inline void deallocate(Elem *p, u32 n)
{
    if (n != 0)
        free(p);
}
static inline void vec_base_dtor(Vec *v) { deallocate(v->start, v->end_of_storage - v->start); }
static inline void vec_dtor(Vec *v)
{
    Elem *last = v->finish;
    destroy(v->start, last);
    vec_base_dtor(v);
}
/* inlined ~MonkeyMapReader() */
static inline void parser_dtor(Parser *p)
{
    p->vt = MonkeyMapReader_vtable;
    vec_dtor(&p->v);
    XmlReader_destruct_base(p);
}

void monkeyMap_load(void)
{
    void *mgr = fileReader();
    Iter it;
    Iter *pit; /* the inlined constructor's / destructor's this */
    s32 buf;
    Parser obj;

    pit = &it;
    FileList_construct(pit);
    FileReader_listDirectory(mgr, pit, D_006EBBF0, D_006EBBE8);
    buf = FileList_findData(pit, D_006EBC00);
    MonkeyMapReader_construct(&obj);
    XmlReader_parse(&obj, buf, FileList_findSize(pit, D_006EBC00), 1);
    parser_dtor(&obj);
    FileList_destruct(pit);
}
