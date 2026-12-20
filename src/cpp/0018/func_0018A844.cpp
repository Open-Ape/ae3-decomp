#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: reduce the four comparison masks to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
};

/* Two 64-slot caches and a shared descriptor table are inferred from the indexed loads. */
struct Record {
    u8 pad[16];
    v4si lo, hi;
    u8 tail[16];
};
struct Slot { Record *object; s32 references; };
struct Descriptor { s32 a, b; };
struct Manager {
    u8 pad[0x18];
    Slot first[64];
    s32 firstCount;
    Slot second[64];
    s32 secondCount;
    u8 pad420[0x1328 - 0x420];
    Descriptor descriptors[];
};

extern "C" {
extern Manager D_0063DD10;
extern const char D_006D09B0[];
extern const u8 D_006AA900[];
int snprintf(char *, u32, const char *, ...);
s32 func_004C2A1C(Manager *, const char *);
void *_Znwj(u32);
void func_0023DC00(Record *, const Name *, s32, s32, const u8 *, s32);
}

extern "C" Record *func_0018A844(const Name *name, u8 flag)
{
    /* matching device: preserve the incoming name during the search. */
    register const Name *key asm("s4") = name;
    for (s32 i = 0; i < 64; ++i) {
        Record *object = D_0063DD10.first[i].object;
        if (!object)
            continue;
        /* matching device: keep the result of both packed comparisons in t3. */
        register s32 match asm("t3") = Eq128(object->lo, key->a) && Eq128(object->hi, key->b);
        /* matching device: test the low byte in t7. */
        register u8 equal asm("t7") = match;
        if (equal) {
            ++D_0063DD10.first[i].references;
            return object;
        }
    }

    if (D_0063DD10.firstCount >= 64)
        return 0;

    char path[64];
    snprintf(path, sizeof(path), D_006D09B0, (const char *)key);
    s32 index = func_004C2A1C(&D_0063DD10, path);
    if (index < 0)
        return 0;

    for (s32 i = 0; i < 64; ++i) {
        if (!D_0063DD10.first[i].object) {
            ++D_0063DD10.firstCount;
            Record *object = (Record *)_Znwj(sizeof(Record));
            func_0023DC00(object, key, D_0063DD10.descriptors[index].a,
                          D_0063DD10.descriptors[index].b, D_006AA900, flag);
            D_0063DD10.first[i].object = object;
            D_0063DD10.first[i].references = 1;
            return object;
        }
    }
    return 0;
}
