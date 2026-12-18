#include "quadword_pair.h"

/* Layout inferred from the two word loads and the three allocation sizes. */
typedef struct {
    s32 a, b;
} Pair;

typedef struct {
    u8 pad[8];
    s32 kind;
    void *object;
} Owner;

typedef struct {
    s32 data[4];
} Request;

void *_Znwj(u32);
s32 func_00252B3C(void *, const char *, s32, s32);
s32 func_00252C18(void *);
void *func_00252E1C(void);
void func_0025B550(void *);
void func_0026DD4C(Request *, s32);
void func_0026DDC8(Request *);
void func_0026DF50(Request *);
void *func_00271668(void);
void func_0036EDFC(const char *);
void func_00371424(void *, QuadwordPair *, s32);
void *func_004E9B44(void *, const char *, Pair, s32);
void *func_004E9C1C(void *, const char *, Pair, s32);
void *func_004E9CF4(void *, const char *, Pair, s32);
s32 sprintf(char *, const char *, ...);
extern char *D_00647BD8[];
extern u8 D_006AE450[], D_006AE460[], D_006AE470[];
extern Pair D_006E4B88, D_006E4B90, D_006E4B98;
extern QuadwordPair D_006E4BA0, D_006E4BC0;
extern char D_006E4BE0[], D_006E4BE8[], D_006E4C00[], D_006E4C10[], D_006E4C20[];

static inline void load_request(char *path, s32 kind, Request *r)
{
    void *table;
    sprintf(path, D_006E4BE8, D_00647BD8[kind]);
    table = func_00252E1C();
    func_00252B3C(table, path, func_00252C18(table), 0);
    func_0026DD4C(r, func_00252B3C(table, path, func_00252C18(table), 0));
    func_0026DF50(r);
    func_0026DDC8(r);
}

void func_004E9568(Owner *owner)
{
    char path[64];
    Request request, other;
    QuadwordPair key;
    void *table;
    u8 *obj;
    /* matching device: keep the request address in s2 across the allocation and file calls. */
    register Request *r asm("s2");
    s32 kind;

    func_0036EDFC(D_006E4BE0);
    if (owner->kind == 5) {
        r = &other;
        /* matching device: set s2 before allocation. */
        __asm__("" : "+r"(r));
        obj = _Znwj(0x280);
        kind = owner->kind;
        func_0025B550(obj);
        *(s32 *)(obj + 0x244) = kind;
        *(s32 *)(obj + 0x23C) = 0;
        *(void **)obj = D_006AE470;
        load_request(path, kind, r);
        func_004E9B44(obj, D_006E4C00, D_006E4B88, 16);
        owner->object = obj;
    } else if (owner->kind == 6) {
        r = &request;
        /* matching device: set s2 before allocation. */
        __asm__("" : "+r"(r));
        obj = _Znwj(0x260);
        kind = owner->kind;
        func_0025B550(obj);
        *(s32 *)(obj + 0x238) = kind;
        *(s32 *)(obj + 0x254) = 0;
        *(void **)obj = D_006AE460;
        load_request(path, kind, r);
        func_004E9C1C(obj, D_006E4C10, D_006E4B90, 16);
        owner->object = obj;
    } else {
        r = &request;
        /* matching device: set s2 before allocation. */
        __asm__("" : "+r"(r));
        obj = _Znwj(0x250);
        kind = owner->kind;
        func_0025B550(obj);
        *(s32 *)(obj + 0x240) = kind;
        *(s32 *)(obj + 0x23C) = 0;
        *(void **)obj = D_006AE450;
        load_request(path, kind, r);
        func_004E9CF4(obj, D_006E4C20, D_006E4B98, 16);
        owner->object = obj;
        if (owner->kind == 2) {
            table = func_00271668();
            key = D_006E4BA0;
            func_00371424(table, &key, 1);
        }
        if (owner->kind == 3) {
            table = func_00271668();
            key = D_006E4BC0;
            func_00371424(table, &key, 1);
        }
    }
}
